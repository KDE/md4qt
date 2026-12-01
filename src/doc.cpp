/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "doc.h"
#include "constants.h"
#include "text_stream.h"

// Qt include.
#include <QMap>
#include <QSharedPointer>
#include <QStack>
#include <QString>
#include <QStringList>
#include <QTextStream>
#include <QVector>
#include <QtClassHelperMacros>

namespace MD
{

//
// WithPosition
//

class WithPositionPrivate
{
public:
    WithPositionPrivate() = default;

    WithPositionPrivate(qsizetype startColumn,
                        qsizetype startLine,
                        qsizetype endColumn,
                        qsizetype endLine)
        : m_startColumn(startColumn)
        , m_startLine(startLine)
        , m_endColumn(endColumn)
        , m_endLine(endLine)
    {
    }

    /*
     * Start column
     */
    qsizetype m_startColumn = -1;
    /*
     * Start line.
     */
    qsizetype m_startLine = -1;
    /*
     * End column.
     */
    qsizetype m_endColumn = -1;
    /*
     * End line.
     */
    qsizetype m_endLine = -1;
};

WithPosition::WithPosition()
    : m_d(new WithPositionPrivate)
{
}

WithPosition::~WithPosition() = default;

WithPosition::WithPosition(const WithPosition &other)
    : m_d(new WithPositionPrivate(*other.m_d))
{
}

WithPosition &WithPosition::operator=(const WithPosition &other)
{
    if (this != &other) {
        *m_d = *other.m_d;
    }

    return *this;
}

WithPosition::WithPosition(qsizetype startColumn,
                           qsizetype startLine,
                           qsizetype endColumn,
                           qsizetype endLine)
    : m_d(new WithPositionPrivate(startColumn,
                                  startLine,
                                  endColumn,
                                  endLine))
{
}

void WithPosition::applyPositions(const WithPosition &other)
{
    if (this != &other) {
        *m_d = *other.m_d;
    }
}

qsizetype WithPosition::startColumn() const
{
    return m_d->m_startColumn;
}

qsizetype WithPosition::startLine() const
{
    return m_d->m_startLine;
}

qsizetype WithPosition::endColumn() const
{
    return m_d->m_endColumn;
}

qsizetype WithPosition::endLine() const
{
    return m_d->m_endLine;
}

void WithPosition::setStartColumn(qsizetype c)
{
    m_d->m_startColumn = c;
}

void WithPosition::setStartLine(qsizetype l)
{
    m_d->m_startLine = l;
}

void WithPosition::setEndColumn(qsizetype c)
{
    m_d->m_endColumn = c;
}

void WithPosition::setEndLine(qsizetype l)
{
    m_d->m_endLine = l;
}

bool WithPosition::isNullPositions() const
{
    return (m_d->m_startColumn == -1 || m_d->m_startLine == -1 || m_d->m_endColumn == -1 || m_d->m_endLine == -1);
}

bool operator==(const WithPosition &l,
                const WithPosition &r)
{
    return (l.startColumn() == r.startColumn()
            && l.startLine() == r.startLine()
            && l.endColumn() == r.endColumn()
            && l.endLine() == r.endLine());
}

//
// Item
//

class ItemPrivate
{
};

Item::Item()
    : m_d(new ItemPrivate)
{
}

Item::~Item() = default;

void Item::writeStartOfLine(QTextStream &) const
{
}

QTextStream &operator<<(QTextStream &stream,
                        const Item &item)
{
    SerialiseHelper helper;

    item.write(stream, &helper);

    return stream;
}

//
// SerialiseHelper
//

class SerialiseHelperPrivate
{
public:
    QStack<const Item *> m_items;
    bool m_first = false;
    bool m_writeEmptyLines = true;
};

SerialiseHelper::SerialiseHelper()
    : m_d(new SerialiseHelperPrivate)
{
}

SerialiseHelper::~SerialiseHelper() = default;

void SerialiseHelper::push(const Item *item)
{
    m_d->m_items.push(item);
}

void SerialiseHelper::pop()
{
    m_d->m_items.pop();
}

void SerialiseHelper::startLine(QTextStream &stream)
{
    for (const auto &item : std::as_const(m_d->m_items)) {
        item->writeStartOfLine(stream);
    }
}

bool SerialiseHelper::isFirst() const
{
    return m_d->m_first;
}

void SerialiseHelper::setFirst(bool on)
{
    m_d->m_first = on;
}

bool SerialiseHelper::writeEmptyLines() const
{
    return m_d->m_writeEmptyLines;
}

void SerialiseHelper::setWriteEmptyLines(bool on)
{
    m_d->m_writeEmptyLines = on;
}

//
// StyleDelim
//

class StyleDelimPrivate
{
public:
    StyleDelimPrivate(int s,
                      EmphasisSymbol symbol)
        : m_style(s)
        , m_symbol(symbol)
    {
    }

    // "int" uses here as users may want to implement other emphasises
    // and use this class to strore theirs delimiters. In this case they
    // can pass value greater StrikethroughText and process theirs stuff.
    // This is just simpler to have "int" here.
    int m_style = TextWithoutFormat;
    EmphasisSymbol m_symbol;
};

StyleDelim::StyleDelim(int s,
                       qsizetype startColumn,
                       qsizetype startLine,
                       qsizetype endColumn,
                       qsizetype endLine,
                       EmphasisSymbol symbol)
    : WithPosition(startColumn,
                   startLine,
                   endColumn,
                   endLine)
    , m_d(new StyleDelimPrivate(s,
                                symbol))
{
}

StyleDelim::~StyleDelim() = default;

StyleDelim::StyleDelim(const StyleDelim &other)
    : WithPosition(other)
    , m_d(new StyleDelimPrivate(*other.m_d))
{
}

StyleDelim &StyleDelim::operator=(const StyleDelim &other)
{
    if (this != &other) {
        WithPosition::operator=(other);
        *m_d = *other.m_d;
    }

    return *this;
}

int StyleDelim::style() const
{
    return m_d->m_style;
}

void StyleDelim::setStyle(int t)
{
    m_d->m_style = t;
}

EmphasisSymbol StyleDelim::symbol() const
{
    return m_d->m_symbol;
}

void StyleDelim::setSymbol(EmphasisSymbol s)
{
    m_d->m_symbol = s;
}

void StyleDelim::write(QTextStream &stream) const
{
    static const QString s_2Underline = QStringLiteral("__");
    static const QString s_2Asterisk = QStringLiteral("**");
    static const QString s_1Underline = QStringLiteral("_");
    static const QString s_1Asterisk = QStringLiteral("*");
    static const QString s_2Tilde = QStringLiteral("~~");
    static const QString s_1Tilde = QStringLiteral("~");

    switch (m_d->m_style) {
    case BoldText: {
        switch (symbol()) {
        case EmphasisSymbol::Underline: {
            stream << s_2Underline;
        } break;

        case EmphasisSymbol::Asterisk:
        default: {
            stream << s_2Asterisk;
        } break;
        }
    } break;

    case ItalicText: {
        switch (symbol()) {
        case EmphasisSymbol::Underline: {
            stream << s_1Underline;
        } break;

        case EmphasisSymbol::Asterisk:
        default: {
            stream << s_1Asterisk;
        } break;
        }
    } break;

    case StrikethroughText: {
        if (endColumn() - startColumn() > 0) {
            stream << s_2Tilde;
        } else {
            stream << s_1Tilde;
        }
    } break;

    default:
        break;
    }
}

bool operator==(const StyleDelim &l,
                const StyleDelim &r)
{
    return (static_cast<WithPosition>(l) == static_cast<WithPosition>(r) && l.style() == r.style());
}

//
// ItemWithOpts
//

class ItemWithOptsPrivate
{
public:
    /*
     * Style options.
     */
    int m_opts = 0;
    /*
     * List of opening emphasises.
     */
    ItemWithOpts::Styles m_openStyles;
    /*
     * List of closing emphasises.
     */
    ItemWithOpts::Styles m_closeStyles;
};

ItemWithOpts::ItemWithOpts()
    : m_d(new ItemWithOptsPrivate)
{
}

ItemWithOpts::~ItemWithOpts() = default;

void ItemWithOpts::applyItemWithOpts(const ItemWithOpts &other)
{
    if (this != &other) {
        WithPosition::applyPositions(other);
        m_d->m_opts = other.m_d->m_opts;
        m_d->m_openStyles = other.m_d->m_openStyles;
        m_d->m_closeStyles = other.m_d->m_closeStyles;
    }
}

int ItemWithOpts::opts() const
{
    return m_d->m_opts;
}

void ItemWithOpts::setOpts(int o)
{
    m_d->m_opts = o;
}

const ItemWithOpts::Styles &ItemWithOpts::openStyles() const
{
    return m_d->m_openStyles;
}

void ItemWithOpts::setOpenStyles(const Styles &s)
{
    m_d->m_openStyles = s;
}

void ItemWithOpts::appendOpenStyle(const StyleDelim &s)
{
    m_d->m_openStyles.append(s);
}

void ItemWithOpts::appendOpenStyles(const Styles &s)
{
    m_d->m_openStyles.append(s);
}

const ItemWithOpts::Styles &ItemWithOpts::closeStyles() const
{
    return m_d->m_closeStyles;
}

void ItemWithOpts::setCloseStyles(const Styles &s)
{
    m_d->m_closeStyles = s;
}

void ItemWithOpts::appendCloseStyle(const StyleDelim &s)
{
    m_d->m_closeStyles.append(s);
}

void ItemWithOpts::appendCloseStyles(const Styles &s)
{
    m_d->m_closeStyles.append(s);
}

void ItemWithOpts::writeOpenStyles(QTextStream &stream) const
{
    for (const auto &s : openStyles()) {
        s.write(stream);
    }
}

void ItemWithOpts::writeCloseStyles(QTextStream &stream) const
{
    for (const auto &s : closeStyles()) {
        s.write(stream);
    }
}

//
// PageBreak
//

class PageBreakPrivate
{
};

PageBreak::PageBreak()
    : m_d(new PageBreakPrivate)
{
}

PageBreak::~PageBreak() = default;

ItemType PageBreak::type() const
{
    return ItemType::PageBreak;
}

Item::SharedPointer PageBreak::clone(Document *doc) const
{
    Q_UNUSED(doc)

    return QSharedPointer<PageBreak>::create();
}

void PageBreak::write(QTextStream &,
                      SerialiseHelper *) const
{
}

//
// HorizontalLine
//

class HorizontalLinePrivate
{
public:
    HorizontalLinePrivate(HorizontalLineSymbol s)
        : m_symbol(s)
    {
    }

    HorizontalLineSymbol m_symbol;
};

HorizontalLine::HorizontalLine(HorizontalLineSymbol s)
    : m_d(new HorizontalLinePrivate(s))
{
}

HorizontalLine::~HorizontalLine() = default;

ItemType HorizontalLine::type() const
{
    return ItemType::HorizontalLine;
}

Item::SharedPointer HorizontalLine::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto h = QSharedPointer<HorizontalLine>::create();
    h->applyPositions(*this);
    h->setSymbol(symbol());

    return h;
}

HorizontalLineSymbol HorizontalLine::symbol() const
{
    return m_d->m_symbol;
}

void HorizontalLine::setSymbol(HorizontalLineSymbol s)
{
    m_d->m_symbol = s;
}

void HorizontalLine::write(QTextStream &stream,
                           SerialiseHelper *) const
{
    static const QString s_asteriskLine = QStringLiteral("***");
    static const QString s_underlineLine = QStringLiteral("___");
    static const QString s_dashLine = QStringLiteral("---");

    switch (symbol()) {
    case HorizontalLineSymbol::Underline: {
        stream << s_underlineLine;
    } break;

    case HorizontalLineSymbol::Dash: {
        stream << s_dashLine;
    } break;

    case HorizontalLineSymbol::Asterisk:
    default: {
        stream << s_asteriskLine;
    } break;
    }
}

//
// Anchor
//

class AnchorPrivate
{
public:
    AnchorPrivate(const QString &l)
        : m_label(l)
    {
    }

    /*
     * Label
     */
    QString m_label;
};

Anchor::Anchor(const QString &l)
    : m_d(new AnchorPrivate(l))
{
}

Anchor::~Anchor() = default;

Item::SharedPointer Anchor::clone(Document *doc) const
{
    Q_UNUSED(doc)

    return QSharedPointer<Anchor>::create(label());
}

ItemType Anchor::type() const
{
    return ItemType::Anchor;
}

const QString &Anchor::label() const
{
    return m_d->m_label;
}

void Anchor::setLabel(const QString &l)
{
    m_d->m_label = l;
}

void Anchor::write(QTextStream &,
                   SerialiseHelper *) const
{
}

//
// RawHtml
//

class RawHtmlPrivate
{
public:
    /*
     * HTML content.
     */
    QString m_text;
};

RawHtml::RawHtml()
    : m_d(new RawHtmlPrivate)
{
}

RawHtml::~RawHtml() = default;

Item::SharedPointer RawHtml::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto h = QSharedPointer<RawHtml>::create();
    h->applyItemWithOpts(*this);
    h->setText(text());

    return h;
}

ItemType RawHtml::type() const
{
    return ItemType::RawHtml;
}

const QString &RawHtml::text() const
{
    return m_d->m_text;
}

void RawHtml::setText(const QString &t)
{
    m_d->m_text = t;
}

void writeMultiline(const QString &text,
                    QTextStream &stream,
                    SerialiseHelper *helper)
{
    QString data = text;

    QTextStream tmp(&data);
    TextStream s(tmp);
    bool firstLine = true;

    while (!s.atEnd()) {
        if (!firstLine) {
            stream << s_newLineChar;
            helper->startLine(stream);
        }

        auto line = s.readLine();
        stream << line.view();
        firstLine = false;
    }
}

void RawHtml::write(QTextStream &stream,
                    SerialiseHelper *helper) const
{
    writeOpenStyles(stream);

    writeMultiline(text(), stream, helper);

    writeCloseStyles(stream);
}

//
// Text
//

class TextPrivate
{
public:
    /*
     * Text content.
     */
    QString m_text;
    /*
     * Original Markdown content.
     */
    QString m_markdown;
};

Text::Text()
    : m_d(new TextPrivate)
{
}

Text::~Text() = default;

void Text::applyText(const Text &t)
{
    if (this != &t) {
        ItemWithOpts::applyItemWithOpts(t);
        setText(t.text());
        setMarkdownContent(t.markdownContent());
    }
}

Item::SharedPointer Text::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto t = QSharedPointer<Text>::create();
    t->applyText(*this);

    return t;
}

ItemType Text::type() const
{
    return ItemType::Text;
}

const QString &Text::text() const
{
    return m_d->m_text;
}

void Text::setText(const QString &t)
{
    m_d->m_text = t;
}

const QString &Text::markdownContent() const
{
    return m_d->m_markdown;
}

void Text::setMarkdownContent(const QString &v)
{
    m_d->m_markdown = v;
}

void Text::write(QTextStream &stream,
                 SerialiseHelper *helper) const
{
    writeOpenStyles(stream);

    QString data = (markdownContent().isEmpty() ? text() : markdownContent());

    for (qsizetype i = 0; i < data.size(); ++i) {
        if (!data[i].isSpace()) {
            if (data[i] == s_minusChar || data[i] == s_equalSignChar || data[i] == s_verticalLineChar) {
                data.insert(i, s_reverseSolidusChar);
            }

            if (helper->isFirst()) {
                data.remove(0, i);
            }

            break;
        }
    }

    stream << data;

    writeCloseStyles(stream);
}

//
// LineBreak
//

class LineBreakPrivate
{
public:
    LineBreakType m_symbol;
};

LineBreak::LineBreak()
    : m_d(new LineBreakPrivate)
{
}

LineBreak::~LineBreak() = default;

Item::SharedPointer LineBreak::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto b = QSharedPointer<LineBreak>::create();
    b->applyText(*this);
    b->setSymbol(symbol());

    return b;
}

ItemType LineBreak::type() const
{
    return ItemType::LineBreak;
}

LineBreakType LineBreak::symbol() const
{
    return m_d->m_symbol;
}

void LineBreak::setSymbol(LineBreakType s)
{
    m_d->m_symbol = s;
}

void LineBreak::write(QTextStream &stream,
                      SerialiseHelper *) const
{
    static const QString s_spaces = QStringLiteral("  ");
    static const QString s_backslash = QStringLiteral("\\");

    switch (symbol()) {
    case LineBreakType::Backslash: {
        stream << s_backslash;
    } break;

    case LineBreakType::Spaces:
    default: {
        stream << s_spaces;
    } break;
    }
}

//
// Block
//

class BlockPrivate
{
public:
    /*
     * Child items.
     */
    Block::Items m_items;
};

Block::Block()
    : m_d(new BlockPrivate)
{
}

Block::~Block() = default;

void Block::applyBlock(const Block &other,
                       Document *doc)
{
    if (this != &other) {
        WithPosition::applyPositions(other);

        m_d->m_items.clear();

        for (const auto &i : other.items()) {
            appendItem(i->clone(doc));
        }
    }
}

const Block::Items &Block::items() const
{
    return m_d->m_items;
}

void Block::setItems(const Items &i)
{
    m_d->m_items = i;
}

void Block::insertItem(qsizetype idx,
                       Item::SharedPointer i)
{
    m_d->m_items.insert(m_d->m_items.cbegin() + idx, i);
}

void Block::appendItem(Item::SharedPointer i)
{
    m_d->m_items.push_back(i);
}

void Block::removeItemAt(qsizetype idx)
{
    if (idx >= 0 && idx < static_cast<qsizetype>(m_d->m_items.size())) {
        m_d->m_items.erase(m_d->m_items.cbegin() + idx);
    }
}

Item::SharedPointer Block::getItemAt(qsizetype idx) const
{
    return m_d->m_items.at(idx);
}

bool Block::isEmpty() const
{
    return m_d->m_items.empty();
}

void Block::write(QTextStream &stream,
                  SerialiseHelper *helper) const
{
    bool firstItem = true;

    for (const auto &item : items()) {
        if (item->type() != MD::ItemType::Anchor) {
            if (!firstItem) {
                stream << s_newLineChar;
                helper->startLine(stream);

                if (helper->writeEmptyLines()) {
                    stream << s_newLineChar;
                    helper->startLine(stream);
                }
            }

            item->write(stream, helper);

            firstItem = false;
        }
    }
}

//
// Paragraph
//

class ParagraphPrivate
{
};

Paragraph::Paragraph()
    : m_d(new ParagraphPrivate)
{
}

Paragraph::~Paragraph() = default;

Item::SharedPointer Paragraph::clone(Document *doc) const
{
    auto p = QSharedPointer<Paragraph>::create();
    p->applyBlock(*this, doc);

    return p;
}

ItemType Paragraph::type() const
{
    return ItemType::Paragraph;
}

void Paragraph::write(QTextStream &stream,
                      SerialiseHelper *helper) const
{
    qsizetype lineNumber = -1;

    helper->setFirst(true);

    for (const auto &item : items()) {
        if (lineNumber == -1) {
            lineNumber = item->startLine();
        }

        if (item->startLine() != lineNumber) {
            stream << s_newLineChar;

            helper->startLine(stream);
        }

        item->write(stream, helper);

        lineNumber = item->endLine();

        helper->setFirst(false);
    }
}

//
// Heading
//

class HeadingPrivate
{
public:
    HeadingPrivate()
        : m_text(new Paragraph)
    {
    }

    /*
     * Content of the heading.
     */
    Heading::ParagraphSharedPointer m_text;
    /*
     * Level of the heading.
     */
    int m_level = 0;
    /*
     * Label of the heading.
     */
    QString m_label;
    /*
     * Original (defined in Markdown with syntax {#}) label of the heading.
     */
    QString m_originalLabel;
    /*
     * List of service characters.
     */
    Heading::Delims m_delims;
    /*
     * Position of the label.
     */
    WithPosition m_labelPos;
    /*
     * Label variants.
     */
    Heading::LabelsVector m_labelVariants;
    /*
     * \brief Heading
     */
    HeadingType m_type = HeadingType::Unknown;
};

Heading::Heading()
    : m_d(new HeadingPrivate)
{
}

Heading::~Heading() = default;

Item::SharedPointer Heading::clone(Document *doc) const
{
    auto h = QSharedPointer<Heading>::create();
    h->setHeadingType(headingType());
    h->applyPositions(*this);
    h->setText(text()->clone(doc).staticCast<Paragraph>());
    h->setLevel(level());
    h->setLabel(label());
    h->setDelims(delims());
    h->setLabelPos(labelPos());
    h->setLabelVariants(labelVariants());
    h->setOriginalLabel(originalLabel());

    if (doc && isLabeled()) {
        for (const auto &label : std::as_const(labelVariants())) {
            doc->insertLabeledHeading(label, h);
        }
    }

    return h;
}

ItemType Heading::type() const
{
    return ItemType::Heading;
}

Heading::ParagraphSharedPointer Heading::text() const
{
    return m_d->m_text;
}

void Heading::setText(ParagraphSharedPointer t)
{
    m_d->m_text = t;
}

int Heading::level() const
{
    return m_d->m_level;
}

void Heading::setLevel(int l)
{
    m_d->m_level = l;
}

bool Heading::isLabeled() const
{
    return m_d->m_label.size() > 0;
}

const QString &Heading::label() const
{
    return m_d->m_label;
}

void Heading::setLabel(const QString &l)
{
    m_d->m_label = l;
}

const QString &Heading::originalLabel() const
{
    return m_d->m_originalLabel;
}

void Heading::setOriginalLabel(const QString &l)
{
    m_d->m_originalLabel = l;
}

const Heading::Delims &Heading::delims() const
{
    return m_d->m_delims;
}

void Heading::setDelims(const Delims &d)
{
    m_d->m_delims = d;
}

const WithPosition &Heading::labelPos() const
{
    return m_d->m_labelPos;
}

void Heading::setLabelPos(const WithPosition &p)
{
    m_d->m_labelPos = p;
}

const Heading::LabelsVector &Heading::labelVariants() const
{
    return m_d->m_labelVariants;
}

void Heading::setLabelVariants(const LabelsVector &vars)
{
    m_d->m_labelVariants = vars;
}

void Heading::appendLabelVariant(const QString &v)
{
    m_d->m_labelVariants.append(v);
}

HeadingType Heading::headingType() const
{
    return m_d->m_type;
}

void Heading::setHeadingType(HeadingType t)
{
    m_d->m_type = t;
}

void Heading::write(QTextStream &stream,
                    SerialiseHelper *helper) const
{
    if (headingType() == HeadingType::ATX || headingType() == HeadingType::Unknown) {
        stream << QString(level(), s_numberSignChar) << s_spaceChar;
    }

    text()->write(stream, helper);

    if (headingType() == HeadingType::Setext) {
        stream << s_newLineChar;
        helper->startLine(stream);

        if (level() == 1) {
            stream << s_equalSignChar;
        } else {
            stream << s_minusChar;
        }
    } else if (!originalLabel().isEmpty()) {
        stream << s_leftCurlyBracketChar << originalLabel() << s_rightCurlyBracketChar;
    }
}

//
// Blockquote
//

class BlockquotePrivate
{
public:
    /*
     * List of service characters.
     */
    Blockquote::Delims m_delims;
};

Blockquote::Blockquote()
    : m_d(new BlockquotePrivate)
{
}

Blockquote::~Blockquote() = default;

Item::SharedPointer Blockquote::clone(Document *doc) const
{
    auto b = QSharedPointer<Blockquote>::create();
    b->applyBlock(*this, doc);
    b->setDelims(delims());

    return b;
}

ItemType Blockquote::type() const
{
    return ItemType::Blockquote;
}

const Blockquote::Delims &Blockquote::delims() const
{
    return m_d->m_delims;
}

void Blockquote::setDelims(const Delims &d)
{
    m_d->m_delims = d;
}

void Blockquote::appendDelim(const WithPosition &p)
{
    m_d->m_delims.append(p);
}

void Blockquote::write(QTextStream &stream,
                       SerialiseHelper *helper) const
{
    helper->push(this);

    writeStartOfLine(stream);

    Block::write(stream, helper);

    helper->pop();
}

void Blockquote::writeStartOfLine(QTextStream &stream) const
{
    stream << s_greaterSignChar << s_spaceChar;
}

//
// ListItem
//

class ListItemPrivate
{
public:
    /*
     * Type of the list.
     */
    ListItem::ListType m_listType = ListItem::Unordered;
    /*
     * Preliminary state of the ordered list.
     */
    ListItem::OrderedListPreState m_orderedListState = ListItem::Start;
    /*
     * Start number of the ordered list.
     */
    int m_startNumber = 1;
    /*
     * Is this list item a task list item?
     */
    bool m_isTaskList = false;
    /*
     * Is this task list item checked?
     */
    bool m_isChecked = false;
    /*
     * Service character position.
     */
    WithPosition m_delim = {};
    /*
     * Task list "checkbox" position.
     */
    WithPosition m_taskDelim = {};
    /*
     * Start symbol of list item.
     */
    ListItemSymbol m_symbol = ListItemSymbol::Unknown;
    /*
     * Offset to start new line with spaces.
     */
    mutable int m_offset = 0;
};

ListItem::ListItem()
    : m_d(new ListItemPrivate)
{
}

ListItem::~ListItem() = default;

Item::SharedPointer ListItem::clone(Document *doc) const
{
    auto l = QSharedPointer<ListItem>::create();
    l->setSymbol(symbol());
    l->applyBlock(*this, doc);
    l->setListType(listType());
    l->setOrderedListPreState(orderedListPreState());
    l->setStartNumber(startNumber());
    l->setTaskList(isTaskList());
    l->setChecked(isChecked());
    l->setDelim(delim());
    l->setTaskDelim(taskDelim());

    return l;
}

ItemType ListItem::type() const
{
    return ItemType::ListItem;
}

ListItem::ListType ListItem::listType() const
{
    return m_d->m_listType;
}

void ListItem::setListType(ListType t)
{
    m_d->m_listType = t;
}

ListItem::OrderedListPreState ListItem::orderedListPreState() const
{
    return m_d->m_orderedListState;
}

void ListItem::setOrderedListPreState(OrderedListPreState s)
{
    m_d->m_orderedListState = s;
}

int ListItem::startNumber() const
{
    return m_d->m_startNumber;
}

void ListItem::setStartNumber(int n)
{
    m_d->m_startNumber = n;
}

bool ListItem::isTaskList() const
{
    return m_d->m_isTaskList;
}

void ListItem::setTaskList(bool on)
{
    m_d->m_isTaskList = on;
}

bool ListItem::isChecked() const
{
    return m_d->m_isChecked;
}

void ListItem::setChecked(bool on)
{
    m_d->m_isChecked = on;
}

const WithPosition &ListItem::delim() const
{
    return m_d->m_delim;
}

void ListItem::setDelim(const WithPosition &d)
{
    m_d->m_delim = d;
}

const WithPosition &ListItem::taskDelim() const
{
    return m_d->m_taskDelim;
}

void ListItem::setTaskDelim(const WithPosition &d)
{
    m_d->m_taskDelim = d;
}

ListItemSymbol ListItem::symbol() const
{
    return m_d->m_symbol;
}

void ListItem::setSymbol(ListItemSymbol s)
{
    m_d->m_symbol = s;
}

void ListItem::write(QTextStream &stream,
                     SerialiseHelper *helper) const
{
    helper->push(this);

    m_d->m_offset = 0;

    switch (symbol()) {
    case ListItemSymbol::Minus: {
        stream << s_minusChar;
        ++m_d->m_offset;
    } break;

    case ListItemSymbol::Plus: {
        stream << s_plusSignChar;
        ++m_d->m_offset;
    } break;

    case ListItemSymbol::Dot: {
        const auto number = QString::number(startNumber());
        stream << number << s_dotChar;
        m_d->m_offset += number.length() + 1;
    } break;

    case ListItemSymbol::Bracket: {
        const auto number = QString::number(startNumber());
        stream << number << s_rightParenthesisChar;
        m_d->m_offset += number.length() + 1;
    } break;

    case ListItemSymbol::Asterisk:
    default: {
        stream << s_asteriskChar;
        ++m_d->m_offset;
    } break;
    }

    stream << s_spaceChar;

    ++m_d->m_offset;

    if (isTaskList()) {
        stream << s_leftSquareBracketChar;

        if (isChecked()) {
            stream << s_xChar;
        } else {
            stream << s_spaceChar;
        }

        stream << s_rightSquareBracketChar << s_spaceChar;
    }

    Block::write(stream, helper);

    helper->pop();
}

void ListItem::writeStartOfLine(QTextStream &stream) const
{
    stream << QString(m_d->m_offset, s_spaceChar);
}

//
// List
//

class ListPrivate
{
public:
    /*
     * Looseness of the list.
     */
    ListLooseness m_looseness = ListLooseness::Unknown;
};

List::List()
    : m_d(new ListPrivate)
{
}

List::~List() = default;

Item::SharedPointer List::clone(Document *doc) const
{
    auto l = QSharedPointer<List>::create();
    l->applyBlock(*this, doc);
    l->setLooseness(looseness());

    return l;
}

ItemType List::type() const
{
    return ItemType::List;
}

ListLooseness List::looseness() const
{
    return m_d->m_looseness;
}

void List::setLooseness(ListLooseness l)
{
    m_d->m_looseness = l;
}

void List::write(QTextStream &stream,
                 SerialiseHelper *helper) const
{
    const auto wasWriteEmptyLines = helper->writeEmptyLines();

    switch (looseness()) {
    case ListLooseness::Tight: {
        helper->setWriteEmptyLines(false);
    } break;

    case ListLooseness::Loose:
    default: {
        helper->setWriteEmptyLines(true);
    } break;
    }

    Block::write(stream, helper);

    helper->setWriteEmptyLines(wasWriteEmptyLines);
}

//
// LinkBase
//

class LinkBasePrivate
{
public:
    LinkBasePrivate()
        : m_p(new Paragraph)
    {
    }

    /*
     * URL.
     */
    QString m_url;
    QString m_title;
    /*
     * Not parsed content of link's description.
     */
    QString m_text;
    /*
     * Markdown ontent of whole link.
     */
    QString m_markdownContent;
    /*
     * Parsed content of link's description.
     */
    LinkBase::ParagraphSharedPointer m_p;
    /*
     * Position of link's description.
     */
    WithPosition m_textPos = {};
    /*
     * URL position.
     */
    WithPosition m_urlPos = {};
};

LinkBase::LinkBase()
    : m_d(new LinkBasePrivate)
{
}

LinkBase::~LinkBase() = default;

void LinkBase::applyLinkBase(const LinkBase &other,
                             Document *doc)
{
    if (this != &other) {
        ItemWithOpts::applyItemWithOpts(other);
        setUrl(other.url());
        setTitle(other.title());
        setText(other.text());
        setP(other.p()->clone(doc).staticCast<Paragraph>());
        setTextPos(other.textPos());
        setUrlPos(other.urlPos());
        setMarkdownContent(other.markdownContent());
    }
}

const QString &LinkBase::url() const
{
    return m_d->m_url;
}

void LinkBase::setUrl(const QString &u)
{
    m_d->m_url = u;
}

const QString &LinkBase::title() const
{
    return m_d->m_title;
}

void LinkBase::setTitle(const QString &t)
{
    m_d->m_title = t;
}

const QString &LinkBase::text() const
{
    return m_d->m_text;
}

void LinkBase::setText(const QString &t)
{
    m_d->m_text = t;
}

bool LinkBase::isEmpty() const
{
    return m_d->m_url.size() <= 0;
}

LinkBase::ParagraphSharedPointer LinkBase::p() const
{
    return m_d->m_p;
}

void LinkBase::setP(ParagraphSharedPointer v)
{
    m_d->m_p = v;
}

const WithPosition &LinkBase::textPos() const
{
    return m_d->m_textPos;
}

void LinkBase::setTextPos(const WithPosition &pos)
{
    m_d->m_textPos = pos;
}

const WithPosition &LinkBase::urlPos() const
{
    return m_d->m_urlPos;
}

void LinkBase::setUrlPos(const WithPosition &pos)
{
    m_d->m_urlPos = pos;
}

const QString &LinkBase::markdownContent() const
{
    return m_d->m_markdownContent;
}

void LinkBase::setMarkdownContent(const QString &md)
{
    m_d->m_markdownContent = md;
}

void LinkBase::write(QTextStream &stream,
                     SerialiseHelper *) const
{
    writeOpenStyles(stream);
    stream << markdownContent();
    writeCloseStyles(stream);
}

//
// Image
//

class ImagePrivate
{
};

Image::Image()
    : m_d(new ImagePrivate)
{
}

Image::~Image() = default;

Item::SharedPointer Image::clone(Document *doc) const
{
    auto i = QSharedPointer<Image>::create();
    i->applyLinkBase(*this, doc);

    return i;
}

ItemType Image::type() const
{
    return ItemType::Image;
}

//
// Link
//

class LinkPrivate
{
public:
    LinkPrivate()
        : m_img(new Image)
    {
    }

    /*
     * Image of the link.
     */
    Link::ImageSharedPointer m_img;
};

Link::Link()
    : m_d(new LinkPrivate)
{
}

Link::~Link() = default;

Item::SharedPointer Link::clone(Document *doc) const
{
    auto l = QSharedPointer<Link>::create();
    l->applyLinkBase(*this, doc);
    l->setImg(img()->clone(doc).staticCast<Image>());

    return l;
}

ItemType Link::type() const
{
    return ItemType::Link;
}

Link::ImageSharedPointer Link::img() const
{
    return m_d->m_img;
}

void Link::setImg(ImageSharedPointer i)
{
    m_d->m_img = i;
}

//
// Code
//

class CodePrivate
{
public:
    CodePrivate(const QString &t,
                bool fensedCode,
                bool inl)
        : m_text(t)
        , m_inlined(inl)
        , m_fensed(fensedCode)
    {
    }

    /*
     * Content of the code.
     */
    QString m_text;
    /*
     * Original Markdown content.
     */
    QString m_markdowm;
    /*
     * Is this code inline?
     */
    bool m_inlined = true;
    /*
     * Is this code a fensed code block?
     */
    bool m_fensed = false;
    /*
     * Syntax of the fensed code lock.
     */
    QString m_syntax;
    /*
     * Position of start service characters.
     */
    WithPosition m_startDelim = {};
    /*
     * Position of ending service characters.
     */
    WithPosition m_endDelim = {};
    /*
     * Position of syntax of fensed code block.
     */
    WithPosition m_syntaxPos = {};
    /*
     * Fensed code symbol.
     */
    FensedCodeSymbol m_fensedSymbol = FensedCodeSymbol::Unknown;
};

Code::Code(const QString &t,
           bool fensedCode,
           bool inl)
    : m_d(new CodePrivate(t,
                          fensedCode,
                          inl))
{
}

Code::~Code() = default;

void Code::applyCode(const Code &other)
{
    if (this != &other) {
        ItemWithOpts::applyItemWithOpts(other);
        setText(other.text());
        setInline(other.isInline());
        setSyntax(other.syntax());
        setSyntaxPos(other.syntaxPos());
        setStartDelim(other.startDelim());
        setEndDelim(other.endDelim());
        setFensedCode(other.isFensedCode());
        setFensedCodeSymbol(other.fensedCodeSymbol());
        setMarkdownContent(other.markdownContent());
    }
}

Item::SharedPointer Code::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto c = QSharedPointer<Code>::create(text(), isFensedCode(), isInline());
    c->applyCode(*this);

    return c;
}

ItemType Code::type() const
{
    return ItemType::Code;
}

const QString &Code::text() const
{
    return m_d->m_text;
}

void Code::setText(const QString &t)
{
    m_d->m_text = t;
}

bool Code::isInline() const
{
    return m_d->m_inlined;
}

void Code::setInline(bool on)
{
    m_d->m_inlined = on;
}

const QString &Code::syntax() const
{
    return m_d->m_syntax;
}

void Code::setSyntax(const QString &s)
{
    m_d->m_syntax = s;
}

const WithPosition &Code::syntaxPos() const
{
    return m_d->m_syntaxPos;
}

void Code::setSyntaxPos(const WithPosition &p)
{
    m_d->m_syntaxPos = p;
}

const WithPosition &Code::startDelim() const
{
    return m_d->m_startDelim;
}

void Code::setStartDelim(const WithPosition &d)
{
    m_d->m_startDelim = d;
}

const WithPosition &Code::endDelim() const
{
    return m_d->m_endDelim;
}

void Code::setEndDelim(const WithPosition &d)
{
    m_d->m_endDelim = d;
}

bool Code::isFensedCode() const
{
    return m_d->m_fensed;
}

void Code::setFensedCode(bool on)
{
    m_d->m_fensed = on;
}

const QString &Code::markdownContent() const
{
    return m_d->m_markdowm;
}

void Code::setMarkdownContent(const QString &v)
{
    m_d->m_markdowm = v;
}

FensedCodeSymbol Code::fensedCodeSymbol() const
{
    return m_d->m_fensedSymbol;
}

void Code::setFensedCodeSymbol(FensedCodeSymbol s)
{
    m_d->m_fensedSymbol = s;
}

void Code::write(QTextStream &stream,
                 SerialiseHelper *helper) const
{
    if (isInline()) {
        writeOpenStyles(stream);

        const QString opener(startDelim().endColumn() - startDelim().startColumn() + 1, s_graveAccentChar);

        stream << opener;

        stream << (markdownContent().isEmpty() ? text() : markdownContent());

        stream << opener;

        writeCloseStyles(stream);
    } else {
        helper->push(this);

        qsizetype delimCount = (isFensedCode() ? startDelim().endColumn() - startDelim().startColumn() + 1 : 3);
        const QChar symbol = (fensedCodeSymbol() == FensedCodeSymbol::Tilde ? s_tildeChar : s_graveAccentChar);

        if (!isFensedCode()) {
            while (text().indexOf(QString(delimCount, symbol)) != -1) {
                ++delimCount;
            }
        }

        const QString opener(delimCount, symbol);

        stream << opener << syntax() << s_newLineChar;
        helper->startLine(stream);

        if (!text().isEmpty()) {
            writeMultiline(text(), stream, helper);

            stream << s_newLineChar;

            helper->startLine(stream);
        }

        stream << opener;

        helper->pop();
    }
}

//
// Math
//

class MathPrivate
{
};

Math::Math()
    : Code({},
           false,
           true)
    , m_d(new MathPrivate)
{
}

Math::~Math() = default;

Item::SharedPointer Math::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto m = QSharedPointer<Math>::create();
    m->applyCode(*this);

    return m;
}

ItemType Math::type() const
{
    return ItemType::Math;
}

const QString &Math::expr() const
{
    return Code::text();
}

void Math::setExpr(const QString &e)
{
    Code::setText(e);
}

void Math::write(QTextStream &stream,
                 SerialiseHelper *helper) const
{
    const auto writeDelims = [&]() {
        if (this->isInline()) {
            stream << s_dollarSignChar;
        } else {
            stream << QString(2, s_dollarSignChar);
        }
    };

    writeOpenStyles(stream);

    writeDelims();

    writeMultiline(expr(), stream, helper);

    if (expr().isEmpty()) {
        stream << s_spaceChar;
    }

    writeDelims();

    writeCloseStyles(stream);
}

//
// TableCell
//

class TableCellPrivate
{
};

TableCell::TableCell()
    : m_d(new TableCellPrivate)
{
}

TableCell::~TableCell() = default;

Item::SharedPointer TableCell::clone(Document *doc) const
{
    auto c = QSharedPointer<TableCell>::create();
    c->applyBlock(*this, doc);

    return c;
}

ItemType TableCell::type() const
{
    return ItemType::TableCell;
}

void TableCell::write(QTextStream &stream,
                      SerialiseHelper *helper) const
{
    for (const auto &item : items()) {
        item->write(stream, helper);
    }
}

//
// TableRow
//

class TableRowPrivate
{
public:
    /*
     * List of cells.
     */
    TableRow::Cells m_cells;
};

TableRow::TableRow()
    : m_d(new TableRowPrivate)
{
}

TableRow::~TableRow() = default;

Item::SharedPointer TableRow::clone(Document *doc) const
{
    auto t = QSharedPointer<TableRow>::create();
    t->applyPositions(*this);

    for (const auto &c : cells()) {
        t->appendCell(c->clone(doc).staticCast<TableCell>());
    }

    return t;
}

ItemType TableRow::type() const
{
    return ItemType::TableRow;
}

const TableRow::Cells &TableRow::cells() const
{
    return m_d->m_cells;
}

void TableRow::setCells(const Cells &c)
{
    m_d->m_cells = c;
}

void TableRow::appendCell(TableCellSharedPointer c)
{
    m_d->m_cells.push_back(c);
}

bool TableRow::isEmpty() const
{
    return m_d->m_cells.empty();
}

void TableRow::write(QTextStream &stream,
                     SerialiseHelper *helper) const
{
    if (cells().isEmpty()) {
        return;
    }

    stream << s_verticalLineChar << s_spaceChar;

    bool first = true;

    for (const auto &cell : cells()) {
        if (!first) {
            stream << s_spaceChar;
        }

        cell->write(stream, helper);

        stream << s_spaceChar << s_verticalLineChar;

        first = false;
    }
}

//
// Table
//

class TablePrivate
{
public:
    /*
     * Rows.
     */
    Table::Rows m_rows;
    /*
     * Columns' alignments.
     */
    Table::ColumnsAlignments m_aligns;
};

Table::Table()
    : m_d(new TablePrivate)
{
}

Table::~Table() = default;

Item::SharedPointer Table::clone(Document *doc) const
{
    auto t = QSharedPointer<Table>::create();
    t->applyPositions(*this);

    for (const auto &r : rows()) {
        t->appendRow(r->clone(doc).staticCast<TableRow>());
    }

    for (int i = 0; i < columnsCount(); ++i) {
        t->setColumnAlignment(i, columnAlignment(i));
    }

    return t;
}

ItemType Table::type() const
{
    return ItemType::Table;
}

const Table::Rows &Table::rows() const
{
    return m_d->m_rows;
}

void Table::setRows(Rows &r)
{
    m_d->m_rows = r;
}

void Table::appendRow(TableRowSharedPointer r)
{
    m_d->m_rows.push_back(r);
}

Table::Alignment Table::columnAlignment(int idx) const
{
    return m_d->m_aligns.at(idx);
}

void Table::setColumnAlignment(int idx,
                               Alignment a)
{
    if (idx + 1 > columnsCount()) {
        m_d->m_aligns.push_back(a);
    } else {
        m_d->m_aligns[idx] = a;
    }
}

int Table::columnsCount() const
{
    return m_d->m_aligns.size();
}

bool Table::isEmpty() const
{
    return (m_d->m_aligns.empty() || m_d->m_rows.empty());
}

void writeAlignment(Table::Alignment a,
                    QTextStream &stream)
{
    static const QString s_left = QStringLiteral(":---");
    static const QString s_center = QStringLiteral(":---:");
    static const QString s_right = QStringLiteral("---:");

    switch (a) {
    case Table::AlignLeft: {
        stream << s_left;
    } break;

    case Table::AlignRight: {
        stream << s_right;
    } break;

    case Table::AlignCenter:
    default: {
        stream << s_center;
    } break;
    }
}

void Table::write(QTextStream &stream,
                  SerialiseHelper *helper) const
{
    if (rows().isEmpty()) {
        return;
    }

    bool first = true;

    for (const auto &row : rows()) {
        if (!first) {
            stream << s_newLineChar;

            helper->startLine(stream);
        }

        row->write(stream, helper);

        if (first) {
            stream << s_newLineChar;

            helper->startLine(stream);

            for (int i = 0; i < columnsCount(); ++i) {
                if (i == 0) {
                    stream << s_verticalLineChar;
                }

                stream << s_spaceChar;

                writeAlignment(columnAlignment(i), stream);

                stream << s_spaceChar << s_verticalLineChar;
            }

            first = false;
        }
    }
}

//
// FootnoteRef
//

class FootnoteRefPrivate
{
public:
    FootnoteRefPrivate(const QString &i)
        : m_id(i)
    {
    }

    /*
     * ID.
     */
    QString m_id;
    /*
     * Markdown content.
     */
    QString m_markdownContent;
    /*
     * Position of ID.
     */
    WithPosition m_idPos;
};

FootnoteRef::FootnoteRef(const QString &i)
    : m_d(new FootnoteRefPrivate(i))
{
}

FootnoteRef::~FootnoteRef() = default;

Item::SharedPointer FootnoteRef::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto f = QSharedPointer<FootnoteRef>::create(id());
    f->applyText(*this);
    f->setIdPos(idPos());
    f->setMarkdownContent(markdownContent());

    return f;
}

ItemType FootnoteRef::type() const
{
    return ItemType::FootnoteRef;
}

const QString &FootnoteRef::id() const
{
    return m_d->m_id;
}

void FootnoteRef::setId(const QString &i)
{
    m_d->m_id = i;
}

const WithPosition &FootnoteRef::idPos() const
{
    return m_d->m_idPos;
}

void FootnoteRef::setIdPos(const WithPosition &pos)
{
    m_d->m_idPos = pos;
}

const QString &FootnoteRef::markdownContent() const
{
    return m_d->m_markdownContent;
}

void FootnoteRef::setMarkdownContent(const QString &md)
{
    m_d->m_markdownContent = md;
}

void FootnoteRef::write(QTextStream &stream,
                        SerialiseHelper *) const
{
    writeOpenStyles(stream);

    stream << markdownContent();

    writeCloseStyles(stream);
}

//
// Footnote
//

class FootnotePrivate
{
public:
    /*
     * Position of ID.
     */
    WithPosition m_idPos = {};
    /*
     * Offset for new line beginning during serialisation.
     */
    mutable qsizetype m_offset = 0;
};

Footnote::Footnote()
    : m_d(new FootnotePrivate)
{
}

Footnote::~Footnote() = default;

Item::SharedPointer Footnote::clone(Document *doc) const
{
    auto f = QSharedPointer<Footnote>::create();
    f->applyBlock(*this, doc);
    f->setIdPos(idPos());

    return f;
}

ItemType Footnote::type() const
{
    return ItemType::Footnote;
}

const WithPosition &Footnote::idPos() const
{
    return m_d->m_idPos;
}

void Footnote::setIdPos(const WithPosition &pos)
{
    m_d->m_idPos = pos;
}

void Footnote::write(QTextStream &stream,
                     SerialiseHelper *helper) const
{
    helper->push(this);

    bool firstItem = true;
    m_d->m_offset = 0;

    for (const auto &item : items()) {
        if (!firstItem) {
            m_d->m_offset = 4;
            stream << s_newLineChar;
            helper->startLine(stream);
            stream << s_newLineChar;
            helper->startLine(stream);
        }

        item->write(stream, helper);

        firstItem = false;
    }

    helper->pop();
}

void Footnote::writeStartOfLine(QTextStream &stream) const
{
    stream << QString(m_d->m_offset, s_spaceChar);
}

//
// Document
//

struct Document::FootnoteWithLabelPrivate {
    FootnoteWithLabelPrivate()
    {
    }

    FootnoteWithLabelPrivate(const QString &label,
                             Document::FootnoteSharedPointer f)
        : m_footnote(f)
        , m_originalLabel(label)
    {
    }

    /*
     * Pointer to footnote.
     */
    Document::FootnoteSharedPointer m_footnote;
    /*
     * Original label (as was in Markdown).
     */
    QString m_originalLabel;
};

Document::FootnoteWithLabel::FootnoteWithLabel()
    : m_d(new FootnoteWithLabelPrivate)
{
}

Document::FootnoteWithLabel::FootnoteWithLabel(const QString &label,
                                               FootnoteSharedPointer f)
    : m_d(new FootnoteWithLabelPrivate(label,
                                       f))
{
}

Document::FootnoteWithLabel::~FootnoteWithLabel() = default;

Document::FootnoteWithLabel::FootnoteWithLabel(const FootnoteWithLabel &other)
    : m_d(new FootnoteWithLabelPrivate(*other.m_d))
{
}

Document::FootnoteWithLabel &Document::FootnoteWithLabel::operator=(const Document::FootnoteWithLabel &other)
{
    if (this != &other) {
        *m_d = *other.m_d;
    }

    return *this;
}

Document::FootnoteSharedPointer Document::FootnoteWithLabel::footnote() const
{
    return m_d->m_footnote;
}

const QString &Document::FootnoteWithLabel::originalLabel() const
{
    return m_d->m_originalLabel;
}

class DocumentPrivate
{
public:
    /*
     * Map of footnotes.
     */
    Document::Footnotes m_footnotes;
    /*
     * Map of shortcut links.
     */
    Document::LabeledLinks m_labeledLinks;
    /*
     * Map of headings.
     */
    Document::LabeledHeadings m_labeledHeadings;
    /*
     * Auxiliary map for resolving headings' ids labels.
     */
    Document::AuxLabelsMap m_auxLabelsMap;
};

Document::Document()
    : m_d(new DocumentPrivate)
{
}

Document::~Document() = default;

ItemType Document::type() const
{
    return ItemType::Document;
}

Item::SharedPointer Document::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto d = QSharedPointer<Document>::create();
    d->applyBlock(*this, d.get());

    for (auto it = m_d->m_footnotes.cbegin(), last = m_d->m_footnotes.cend(); it != last; ++it) {
        d->insertFootnote(it.key(),
                          it.value().originalLabel(),
                          it.value().footnote()->clone(d.get()).staticCast<Footnote>());
    }

    for (auto it = m_d->m_labeledLinks.cbegin(), last = m_d->m_labeledLinks.cend(); it != last; ++it) {
        d->insertLabeledLink(it.key(), it.value()->clone(d.get()).staticCast<Link>());
    }

    d->setAuxLabelsMap(auxLabelsMap());

    return d;
}

const Document::Footnotes &Document::footnotesMap() const
{
    return m_d->m_footnotes;
}

void Document::setFootnotesMap(const Footnotes &f)
{
    m_d->m_footnotes = f;
}

void Document::insertFootnote(const QString &id,
                              const QString &originalLabel,
                              FootnoteSharedPointer fn)
{
    m_d->m_footnotes.insert(id, FootnoteWithLabel{originalLabel, fn});
}

const Document::LabeledLinks &Document::labeledLinks() const
{
    return m_d->m_labeledLinks;
}

void Document::setLabeledLinks(const LabeledLinks &l)
{
    m_d->m_labeledLinks = l;
}

void Document::insertLabeledLink(const QString &label,
                                 LinkSharedPointer lnk)
{
    m_d->m_labeledLinks.insert(label, lnk);
}

const Document::LabeledHeadings &Document::labeledHeadings() const
{
    return m_d->m_labeledHeadings;
}

void Document::setLabeledHeadings(const LabeledHeadings &h)
{
    m_d->m_labeledHeadings = h;
}

void Document::insertLabeledHeading(const QString &label,
                                    HeadingSharedPointer h)
{
    m_d->m_labeledHeadings.insert(label, h);
}

const Document::AuxLabelsMap &Document::auxLabelsMap() const
{
    return m_d->m_auxLabelsMap;
}

void Document::setAuxLabelsMap(const AuxLabelsMap &m)
{
    m_d->m_auxLabelsMap = m;
}

void Document::insertAuxLabel(const QString &label,
                              const QString &path)
{
    if (!m_d->m_auxLabelsMap.contains(label)) {
        m_d->m_auxLabelsMap.insert(label, {});
    }

    m_d->m_auxLabelsMap[label].insert(path, 0);
}

qsizetype Document::getAuxLabelCounter(const QString &label,
                                       const QString &path)
{
    const auto it = m_d->m_auxLabelsMap.constFind(label);

    if (it != m_d->m_auxLabelsMap.constEnd()) {
        const auto cit = it->constFind(path);

        if (cit != it->constEnd()) {
            return cit.value();
        }
    }

    return 0;
}

void Document::incrementAuxLabelCounter(const QString &label,
                                        const QString &path)
{
    ++m_d->m_auxLabelsMap[label][path];
}

void Document::write(QTextStream &stream,
                     SerialiseHelper *helper) const
{
    Block::write(stream, helper);

    bool first = true;

    if (!footnotesMap().isEmpty()
        && (items().count() > 1 || (items().count() == 1 && items().at(0)->type() != MD::ItemType::Anchor))) {
        stream << s_newLineChar << s_newLineChar;
    }

    for (auto it = footnotesMap().cbegin(), last = footnotesMap().cend(); it != last; ++it) {
        if (!first) {
            stream << s_newLineChar << s_newLineChar;
        }

        stream
            << s_leftSquareBracketChar
            << it.value().originalLabel()
            << s_rightSquareBracketChar
            << s_colonChar
            << s_spaceChar;

        it.value().footnote()->write(stream, helper);

        first = false;
    }

    if (!labeledLinks().isEmpty()) {
        stream << s_newLineChar << s_newLineChar;
    }

    for (auto it = labeledLinks().cbegin(), last = labeledLinks().cend(); it != last; ++it) {
        it.value()->write(stream, helper);

        stream << s_newLineChar;
    }

    if (labeledLinks().isEmpty()) {
        stream << s_newLineChar;
    }
}

} /* namespace MD */
