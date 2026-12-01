/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

#ifndef MD4QT_MD_DOC_H_INCLUDED
#define MD4QT_MD_DOC_H_INCLUDED

// md4qt include.
#include "md4qt_export.h"

// Qt include.
#include <QMap>
#include <QScopedPointer>
#include <QSharedPointer>
#include <QVector>

/*!
 * \headerfile md4qt/doc.h
 * \inmodule md4qt
 * \title Document
 * \brief Document's tree.
 */

namespace MD
{

//
// ItemType
//

/*!
 * \enum MD::ItemType
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief Enumeration of item types.
 *
 * \value Heading Heading.
 * \value Text Text.
 * \value Paragraph Paragraph.
 * \value LineBreak Line break.
 * \value Blockquote Blockquote.
 * \value ListItem List item.
 * \value List List.
 * \value Link Link.
 * \value Image Image.
 * \value Code Code.
 * \value TableCell Table cell.
 * \value TableRow Table row.
 * \value Table Table.
 * \value FootnoteRef Footnote ref.
 * \value Footnote Footnote.
 * \value Document Document.
 * \value PageBreak Page break.
 * \value Anchor Anchor.
 * \value HorizontalLine Horizontal line.
 * \value RawHtml Raw HTML.
 * \value Math Math expression.
 * \value YamlHeader YAML Header.
 * \value UserDefined Start item for user-defined types.
 */
enum class ItemType : int {
    Heading = 0,
    Text,
    Paragraph,
    LineBreak,
    Blockquote,
    ListItem,
    List,
    Link,
    Image,
    Code,
    TableCell,
    TableRow,
    Table,
    FootnoteRef,
    Footnote,
    Document,
    PageBreak,
    Anchor,
    HorizontalLine,
    RawHtml,
    Math,
    YamlHeader,
    UserDefined = 255
}; // enum class ItemType

//
// WithPosition
//

class WithPositionPrivate;

/*!
 * \class MD::WithPosition
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Base for any thing with start and end position.
 *
 * Such information may be needed for syntax highlighters, for example.
 *
 * \note Start position of the document has coordinates (0, 0).
 */
class MD4QT_EXPORT WithPosition
{
public:
    /*!
     * Default constructor.
     *
     * All positions will be set to -1.
     */
    WithPosition();
    virtual ~WithPosition();

    WithPosition(const WithPosition &other);
    WithPosition &operator=(const WithPosition &other);

    /*!
     * Initializing constructor with all positions.
     *
     * \a startColumn Start column.
     *
     * \a startLine Start line.
     *
     * \a endColumn End column.
     *
     * \a endLine End line.
     */
    WithPosition(qsizetype startColumn,
                 qsizetype startLine,
                 qsizetype endColumn,
                 qsizetype endLine);

    /*!
     * Apply positions to this from other.
     *
     * \a other Positions to apply.
     */
    void applyPositions(const WithPosition &other);

    /*!
     * Returns start column.
     */
    qsizetype startColumn() const;

    /*!
     * Returns start line.
     */
    qsizetype startLine() const;

    /*!
     * Returns end column.
     */
    qsizetype endColumn() const;

    /*!
     * Returns end line.
     */
    qsizetype endLine() const;

    /*!
     * Set start column.
     *
     * \a c New value.
     */
    void setStartColumn(qsizetype c);

    /*!
     * Set start line.
     *
     * \a l New value.
     */
    void setStartLine(qsizetype l);

    /*!
     * Set end column.
     *
     * \a c New value.
     */
    void setEndColumn(qsizetype c);

    /*!
     * Set end line.
     *
     * \a l New value.
     */
    void setEndLine(qsizetype l);

    /*!
     * Returns whether this positions is null (not set).
     */
    bool isNullPositions() const;

private:
    QScopedPointer<WithPositionPrivate> m_d;
}; // class WithPosition

/*!
 * \relates MD::WithPosition
 * \relates md4qt/doc.h
 *
 * Returns whether both are equal.
 *
 * \a l Left operand.
 *
 * \a r Right operand.
 */
MD4QT_EXPORT bool operator==(const WithPosition &l,
                             const WithPosition &r);

class Document;
class SerialiseHelper;

//
// Item
//

class ItemPrivate;

/*!
 * \class MD::Item
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Base class for item in Markdown document.
 *
 * All items in MD::Document derived from this class. Main thing that this class does
 * is a virtual method MD::Item::type that return type of the item, so when working
 * with MD::Document a developer can know what type of item he has a pointer to.
 */
class MD4QT_EXPORT Item : public WithPosition
{
protected:
    /*!
     * Default constructor.
     */
    Item();

public:
    ~Item() override;

    /*!
     * \typealias MD::Item::SharedPointer
     *
     * Type of smart pointer to item.
     */
    using SharedPointer = QSharedPointer<Item>;

    /*!
     * Returns type of the item.
     */
    virtual ItemType type() const = 0;

    /*!
     * Clone this item.
     *
     * \a doc Parent of new item.
     */
    virtual Item::SharedPointer clone(Document *doc = nullptr) const = 0;

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    virtual void write(QTextStream &stream,
                       SerialiseHelper *helper) const = 0;

    /*!
     * Serialise start of line
     *
     * \a stream Stream.
     */
    virtual void writeStartOfLine(QTextStream &stream) const;

private:
    Q_DISABLE_COPY(Item)

    QScopedPointer<ItemPrivate> m_d;
}; // class Item

/*!
 * Serialise item into Markdown.
 *
 * \a stream Stream.
 *
 * \a item Item.
 */
MD4QT_EXPORT QTextStream &operator<<(QTextStream &stream,
                                     const Item &item);

//
// SerialiseHelper
//

class SerialiseHelperPrivate;

/*!
 * \class MD::SerialiseHelper
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Helper for serialisation.
 *
 * This helps to handle parenting during serialisation, to
 * start new lines of parents.
 */
class MD4QT_EXPORT SerialiseHelper final
{
public:
    SerialiseHelper();
    ~SerialiseHelper();

    /*!
     * Push new item.
     *
     * \a item Item.
     */
    void push(const Item *item);

    /*!
     * Pop last item.
     */
    void pop();

    /*!
     * Start line.
     *
     * \a stream Stream.
     */
    void startLine(QTextStream &stream);

    /*!
     * Returns whether serialiser at the first item in the block.
     *
     * \note Only paragraph sets this flag at this time.
     */
    bool isFirst() const;

    /*!
     * Set whether serialiser at the first item in the block.
     *
     * \note Only paragraph sets this flag at this time.
     *
     * \a on Value.
     */
    void setFirst(bool on = true);

    /*!
     * Returns whether serialiser should add empty lines between blocks.
     */
    bool writeEmptyLines() const;

    /*!
     * Set whether serialiser should add empty lines between blocks.
     *
     * \a on Value.
     */
    void setWriteEmptyLines(bool on = true);

private:
    Q_DISABLE_COPY(SerialiseHelper)

    QScopedPointer<SerialiseHelperPrivate> m_d;
}; // class SerialiseHelper

/*!
 * \relates md4qt/doc.h
 *
 * Serialise multi-lined content.
 *
 * \a text Multi-line data.
 *
 * \a stream Stream.
 *
 * \a helper Serialiser helper.
 */
MD4QT_EXPORT void writeMultiline(const QString &text,
                                 QTextStream &stream,
                                 SerialiseHelper *helper);

//
// TextOption
//

/*!
 * \enum MD::TextOption
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief Text option.
 *
 * \value TextWithoutFormat No format.
 * \value BoldText Bold text.
 * \value ItalicText Italic text.
 * \value StrikethroughText Strikethrough.
 */
enum TextOption {
    TextWithoutFormat = 0,
    BoldText = 1,
    ItalicText = 2,
    StrikethroughText = 4
}; // enum TextOption

//
// EmphasisSymbol
//

/*!
 * \enum MD::EmphasisSymbol
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief Emphasis symbol.
 *
 * \value Unknown Not set.
 * \value Asterisk Asterisk.
 * \value Underline Underline.
 * \value Tilde Tilde.
 * \value UserDefined User defined.
 */
enum class EmphasisSymbol : int {
    Unknown = 0,
    Asterisk,
    Underline,
    Tilde,
    UserDefined
}; // enum EmphasisSymbol

//
// StyleDelim
//

class StyleDelimPrivate;

/*!
 * \class MD::StyleDelim
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Emphasis in the Markdown document.
 *
 * Information about where empasises start and end is needed for syntax highlighters.
 * Any item in MD::Paragraph is MD::ItemWithOpts that stores information about
 * openers and closer of emphasises if they are presented before/after the given item
 * in paragraph. A developer may just check MD::ItemWithOpts::openStyles and
 * MD::ItemWithOpts::closeStyles for data in them, and he will know all information
 * about delimiters that started or ended style of the item.
 *
 * Such information may be needed for developing additional styles (plugins), superscripts, subscripts,
 * for example.
 *
 * \sa MD::ItemWithOpts
 */
class MD4QT_EXPORT StyleDelim : public WithPosition
{
public:
    /*!
     * Initializing constructor.
     *
     * \a s Style. Actualy it's an ORed combination of MD::TextOption.
     *
     * \a startColumn Start column.
     *
     * \a startLine Start line.
     *
     * \a endColumn End column.
     *
     * \a endLine End line.
     *
     * \a symbol Symbol.
     */
    StyleDelim(int s,
               qsizetype startColumn,
               qsizetype startLine,
               qsizetype endColumn,
               qsizetype endLine,
               EmphasisSymbol symbol = EmphasisSymbol::Unknown);

    ~StyleDelim() override;

    StyleDelim(const StyleDelim &other);
    StyleDelim &operator=(const StyleDelim &other);

    /*!
     * Returns style.
     */
    int style() const;

    /*!
     * Set style.
     *
     * \a t New value.
     */
    void setStyle(int t);

    /*!
     * Returns emphasis sybol.
     */
    EmphasisSymbol symbol() const;

    /*!
     * Set emphasis symbol.
     *
     * \a s Symbol.
     */
    void setSymbol(EmphasisSymbol s);

    /*!
     * Serialise style into Markdown.
     *
     * \a stream Stream.
     */
    virtual void write(QTextStream &stream) const;

private:
    QScopedPointer<StyleDelimPrivate> m_d;
}; // class StyleDelim

/*!
 * \relates MD::StyleDelim
 * \relates md4qt/doc.h
 *
 * \brief Returns whether both are equal.
 *
 * \a l Left operand.
 *
 * \a r Right operand.
 */
MD4QT_EXPORT bool operator==(const StyleDelim &l,
                             const StyleDelim &r);

//
// ItemWithOpts
//

class ItemWithOptsPrivate;

/*!
 * \class MD::ItemWithOpts
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Base class for items with style options.
 *
 * Base class for items that can have style options.
 * These are all items in Paragraph.
 */
class MD4QT_EXPORT ItemWithOpts : public Item
{
protected:
    /*!
     * Default constructor.
     */
    ItemWithOpts();

public:
    ~ItemWithOpts() override;

    /*!
     * Apply other item with options to this.
     *
     * \a other Value to apply.
     */
    void applyItemWithOpts(const ItemWithOpts &other);

    /*!
     * \typealias MD::ItemWithOpts::Styles
     *
     * Type of list of emphasis.
     */
    using Styles = QVector<StyleDelim>;

    /*!
     * Returns style options.
     */
    int opts() const;

    /*!
     * Set style options.
     *
     * \a o New value.
     */
    void setOpts(int o);

    /*!
     * Returns list of all opening emphasises.
     */
    const Styles &openStyles() const;

    /*!
     * Set the list of all opening emphasises.
     *
     * \a s The list of all opening emphasises.
     */
    void setOpenStyles(const Styles &s);

    /*!
     * Append opening style delimiter.
     *
     * \a s Style delimiter.
     */
    void appendOpenStyle(const StyleDelim &s);

    /*!
     * Append opening styles delimiters.
     *
     * \a s Styles delimiters.
     */
    void appendOpenStyles(const Styles &s);

    /*!
     * Returns list of all closing emphasises.
     */
    const Styles &closeStyles() const;

    /*!
     * Set the list of all closing emphasises.
     *
     * \a s The list of all closing emphasises.
     */
    void setCloseStyles(const Styles &s);

    /*!
     * Append closing style delimiter.
     *
     * \a s Style delimiter.
     */
    void appendCloseStyle(const StyleDelim &s);

    /*!
     * Append closing styles delimiters.
     *
     * \a s Styles delimiters.
     */
    void appendCloseStyles(const Styles &s);

protected:
    /*!
     * Serialise open style delimiters.
     *
     * \a stream Stream.
     */
    void writeOpenStyles(QTextStream &stream) const;

    /*!
     * Serialise close style delimiters.
     *
     * \a stream Stream.
     */
    void writeCloseStyles(QTextStream &stream) const;

private:
    Q_DISABLE_COPY(ItemWithOpts)

    QScopedPointer<ItemWithOptsPrivate> m_d;
}; // class ItemWithOpts

//
// PageBreak
//

class PageBreakPrivate;

/*!
 * \class MD::PageBreak
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Page break.
 *
 * Like MD::Anchor starts a file in MD::Document, MD::PageBreak ends a file.
 * MD::PageBreak may appear in MD::Document only in recursive mode.
 *
 * \note The last file in the document does not have a page break.
 */
class MD4QT_EXPORT PageBreak final : public Item
{
public:
    /*!
     * Default constructor.
     */
    PageBreak();
    ~PageBreak() override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Clone this page break.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Serialise style into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(PageBreak)

    QScopedPointer<PageBreakPrivate> m_d;
}; // class PageBreak

//
// HorizontalLineSymbol
//

/*!
 * \enum MD::HorizontalLineSymbol
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief Horizontal line symbol.
 *
 * \value Unknown Not set.
 * \value Asterisk Asterisk.
 * \value Underline Underline.
 * \value Dash Dash.
 */
enum class HorizontalLineSymbol : int {
    Unknown = 0,
    Asterisk,
    Underline,
    Dash
}; // enum HorizontalLineSymbol

//
// HorizontalLine
//

class HorizontalLinePrivate;

/*!
 * \class MD::HorizontalLine
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Horizontal line.
 *
 * Thematic break in Markdown file. In HTML this is usually a \c {<hr />} tag.
 */
class MD4QT_EXPORT HorizontalLine final : public Item
{
public:
    /*!
     * Default constructor.
     */
    explicit HorizontalLine(HorizontalLineSymbol s = HorizontalLineSymbol::Unknown);
    ~HorizontalLine() override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Clone this horizontal line.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns horizontal line sybol.
     */
    HorizontalLineSymbol symbol() const;

    /*!
     * Set horizontal line symbol.
     *
     * \a s Symbol.
     */
    void setSymbol(HorizontalLineSymbol s);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(HorizontalLine)

    QScopedPointer<HorizontalLinePrivate> m_d;
}; // class HorizontalLine

//
// Anchor
//

class AnchorPrivate;

/*!
 * \class MD::Anchor
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Just an anchor.
 *
 * This library supports recursive Markdown parsing - parsed Markdown file may has links
 * to other Markdown files, that may be parsed recursively with the root file.
 * So in the resulting document can be represented more than one Markdown file. Each file in the
 * document starts with MD::Anchor, it just shows that during traversing through
 * the document you reached new file.
 */
class MD4QT_EXPORT Anchor final : public Item
{
public:
    /*!
     * Initializing constructor.
     *
     * \a l Label.
     */
    explicit Anchor(const QString &l);
    ~Anchor() override;

    /*!
     * Clone this anchor.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns item type.
     */
    ItemType type() const override;

    /*!
     * Returns label of this anchor.
     */
    const QString &label() const;

    /*!
     * Set label.
     *
     * \a l New label value.
     */
    void setLabel(const QString &l);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Anchor)

    QScopedPointer<AnchorPrivate> m_d;
}; // class Anchor

//
// RawHtml
//

class RawHtmlPrivate;

/*!
 * \class MD::RawHtml
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Raw HTML.
 *
 * HTML injection in Markdown. When converting to HTML this item should be converted to HTML
 * by inserting returned by MD::RawHtml::text string.
 */
class MD4QT_EXPORT RawHtml final : public ItemWithOpts
{
public:
    /*!
     * Default constructor.
     */
    RawHtml();
    ~RawHtml() override;

    /*!
     * Clone this raw HTML.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns HTML content.
     */
    const QString &text() const;

    /*!
     * Set HTML content.
     *
     * \a t New value.
     */
    void setText(const QString &t);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(RawHtml)

    QScopedPointer<RawHtmlPrivate> m_d;
}; // class RawHtml

//
// Text
//

class TextPrivate;

/*!
 * \class MD::Text
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Text item in Paragraph.
 *
 * Regular text in paragraph. Information in these items in paragraph is a subject
 * for custom plugins implementation.
 */
class MD4QT_EXPORT Text : public ItemWithOpts
{
public:
    /*!
     * Default constructor.
     */
    Text();
    ~Text() override;

    /*!
     * Apply other text to this.
     *
     * \a t Value to apply.
     */
    void applyText(const Text &t);

    /*!
     * Clone this text item.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns text content.
     */
    const QString &text() const;

    /*!
     * Set text content.
     *
     * \a t New value.
     */
    void setText(const QString &t);

    /*!
     * Returns original Markdown content.
     */
    const QString &markdownContent() const;

    /*!
     * Set original Markdown content.
     *
     * \a v Value.
     */
    void setMarkdownContent(const QString &v);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Text)

    QScopedPointer<TextPrivate> m_d;
}; // class Text

//
// LineBreakType
//

/*!
 * \enum MD::LineBreakType
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief Line break type.
 *
 * \value Unknown Not set.
 * \value Spaces Defined with spaces.
 * \value Backslash Defined with backslash.
 */
enum class LineBreakType : int {
    Unknown = 0,
    Spaces,
    Backslash
}; // enum LineBreakType

//
// LineBreak
//

class LineBreakPrivate;

/*!
 * \class MD::LineBreak
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Line break.
 *
 * Line break in Markdown. This item in HTML is a usual \c {<br />}.
 */
class MD4QT_EXPORT LineBreak final : public Text
{
public:
    /*!
     * Default constructor.
     */
    LineBreak();
    ~LineBreak() override;

    /*!
     * Clone this line break.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns type of line break.
     */
    LineBreakType symbol() const;

    /*!
     * Set line break type.
     *
     * \a s Symbol.
     */
    void setSymbol(LineBreakType s);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(LineBreak)

    QScopedPointer<LineBreakPrivate> m_d;
}; // class LineBreak

//
// Block
//

class BlockPrivate;

/*!
 * \class MD::Block
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Abstract block (storage of child items).
 *
 * Base class for any item in MD::Document that may has children items.
 *
 * \sa MD::Paragraph, MD::Blockquote, MD::List, MD::ListItem, MD::TableCell, MD::Footnote.
 */
class MD4QT_EXPORT Block : public Item
{
protected:
    /*!
     * Default constructor.
     */
    Block();

public:
    ~Block() override;

    /*!
     * \typealias MD::Block::Items
     *
     * Type of list of children.
     */
    using Items = QVector<Item::SharedPointer>;

    /*!
     * Apply other block to this.
     *
     * \a other Value to apply.
     *
     * \a doc Parent of new item.
     */
    void applyBlock(const Block &other,
                    Document *doc = nullptr);

    /*!
     * Returns list of child items.
     */
    const Items &items() const;

    /*!
     * Set list of child items.
     *
     * \a i List of child items.
     */
    void setItems(const Items &i);

    /*!
     * Insert child item at given position.
     *
     * \a idx Index where insert.
     *
     * \a i Item to insert.
     */
    void insertItem(qsizetype idx,
                    Item::SharedPointer i);

    /*!
     * Append child item.
     *
     * \a i Item to append.
     */
    void appendItem(Item::SharedPointer i);

    /*!
     * Remove child item at the given position.
     *
     * \a idx Index where to remove.
     */
    void removeItemAt(qsizetype idx);

    /*!
     * Returns child item at the given position.
     *
     * \a idx Index.
     */
    Item::SharedPointer getItemAt(qsizetype idx) const;

    /*!
     * Returns whether there are no children.
     */
    bool isEmpty() const;

    /*!
     * Serialise style into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Block)

    QScopedPointer<BlockPrivate> m_d;
}; // class Block

//
// Paragraph
//

class ParagraphPrivate;

/*!
 * \class MD::Paragraph
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Paragraph.
 *
 * Block of inline items, such as MD::Text, MD::Link, MD::Image,
 * MD::RawHtml, MD::Code, MD::Math, MD::LineBreak, MD::FootnoteRef.
 */
class MD4QT_EXPORT Paragraph final : public Block
{
public:
    /*!
     * Default constructor.
     */
    Paragraph();
    ~Paragraph() override;

    /*!
     * Clone this paragraph.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Paragraph)

    QScopedPointer<ParagraphPrivate> m_d;
}; // class Paragraph

//
// HeadingType
//

/*!
 * \enum MD::HeadingType
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief Heading type.
 *
 * \value Unknown Not set.
 * \value Setext Setext heading.
 * \value ATX ATX heading.
 */
enum class HeadingType : int {
    Unknown = 0,
    Setext,
    ATX
}; // enum HeadingType

//
// Heading
//

class HeadingPrivate;

/*!
 * \class MD::Heading
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Heading.
 *
 * Any heading in Markdown.
 */
class MD4QT_EXPORT Heading final : public Item
{
public:
    /*!
     * Default constructor.
     */
    Heading();
    ~Heading() override;

    /*!
     * \typealias MD::Heading::Delims
     *
     * Type of list of service chanracters.
     */
    using Delims = QVector<WithPosition>;

    /*!
     * Clone this heading.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * \typealias MD::Heading::ParagraphSharedPointer
     *
     * Type of smart pointer to paragraph.
     */
    using ParagraphSharedPointer = QSharedPointer<Paragraph>;

    /*!
     * Returns content of the heading.
     */
    ParagraphSharedPointer text() const;

    /*!
     * Set content of the heading.
     *
     * \a t New value.
     */
    void setText(ParagraphSharedPointer t);

    /*!
     * Returns level of the heading.
     */
    int level() const;

    /*!
     * Set level of the heading.
     *
     * \a l New value.
     */
    void setLevel(int l);

    /*!
     * Returns whether this heading has label?
     */
    bool isLabeled() const;

    /*!
     * Returns label of the heading.
     */
    const QString &label() const;

    /*!
     * Set label of the heading.
     *
     * \a l New value.
     */
    void setLabel(const QString &l);

    /*!
     * Returns original (defined in Markdown with syntax {#}) label of the heading.
     */
    const QString &originalLabel() const;

    /*!
     * Set original (defined in Markdown with syntax {#}) label of the heading.
     *
     * \a l New value.
     */
    void setOriginalLabel(const QString &l);

    /*!
     * Returns list of service characters.
     */
    const Delims &delims() const;

    /*!
     * Set list of service characters.
     *
     * \a d New value.
     */
    void setDelims(const Delims &d);

    /*!
     * Returns position of a label in the heading.
     */
    const WithPosition &labelPos() const;

    /*!
     * Set position of a label in the heading.
     *
     * \a p New value.
     */
    void setLabelPos(const WithPosition &p);

    /*!
     * \typealias MD::Heading::LabelsVector
     *
     * Type of a vector of labels.
     */
    using LabelsVector = QStringList;

    /*!
     * Returns label variants.
     */
    const LabelsVector &labelVariants() const;

    /*!
     * Set label variants.
     *
     * \a vars New value.
     */
    void setLabelVariants(const LabelsVector &vars);

    /*!
     * Append label variant.
     *
     * \a v Label variant.
     */
    void appendLabelVariant(const QString &v);

    /*!
     * Returns heading type.
     */
    HeadingType headingType() const;

    /*!
     * Set heading type.
     *
     * \a t Type.
     */
    void setHeadingType(HeadingType t);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Heading)

    QScopedPointer<HeadingPrivate> m_d;
}; // class Heading

//
// Blockquote
//

class BlockquotePrivate;

/*!
 * \class MD::Blockquote
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Blockquote.
 *
 * Blockquote block in Markdown.
 */
class MD4QT_EXPORT Blockquote final : public Block
{
public:
    /*!
     * Default constructor.
     */
    Blockquote();
    ~Blockquote() override;

    /*!
     * Clone this blockquote.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * \typealias MD::Blockquote::Delims
     *
     * Type of a list of service characters.
     */
    using Delims = QVector<WithPosition>;

    /*!
     * Returns list of service characters.
     */
    const Delims &delims() const;

    /*!
     * Set list of service characters.
     *
     * \a d List of service characters.
     */
    void setDelims(const Delims &d);

    /*!
     * Append service character position.
     *
     * \a p Service character position.
     */
    void appendDelim(const WithPosition &p);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

    /*!
     * Serialise start of line
     *
     * \a stream Stream.
     */
    void writeStartOfLine(QTextStream &stream) const override;

private:
    Q_DISABLE_COPY(Blockquote)

    QScopedPointer<BlockquotePrivate> m_d;
}; // class Blockquote

//
// ListItemSymbol
//

/*!
 * \enum MD::ListItemSymbol
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief List item symbol.
 *
 * \value Unknown Not set.
 * \value Minus Unorder list item starting with "-".
 * \value Plus Unordered list item starting with "+".
 * \value Asterisk Unordered list item starting with "*".
 * \value Dot Ordered list item starting with ".".
 * \value Bracket Ordered list item starting with ")".
 */
enum class ListItemSymbol : int {
    Unknown = 0,
    Minus,
    Plus,
    Asterisk,
    Dot,
    Bracket
}; // enum ListItemSymbol

//
// ListItem
//

class ListItemPrivate;

/*!
 * \class MD::ListItem
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief List item in a list.
 *
 * List item in a list. List may has only list items, all other content is stored in list items.
 *
 * \sa MD::List
 */
class MD4QT_EXPORT ListItem final : public Block
{
public:
    /*!
     * Default constructor.
     */
    ListItem();
    ~ListItem() override;

    /*!
     * Clone this list item.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * \enum MD::ListItem::ListType
     *
     * Type of the list.
     *
     * \value Ordered Ordered.
     * \value Unordered Unordered.
     */
    enum ListType {
        Ordered,
        Unordered
    }; // enum ListType

    /*!
     * \enum MD::ListItem::OrderedListPreState
     *
     * Preliminary state of the ordered list.
     *
     * \value Start Start item.
     * \value Continue Continue of the list.
     */
    enum OrderedListPreState {
        Start,
        Continue
    }; // enum OrderedListPreState

    /*!
     * Returns type of the list.
     */
    ListType listType() const;

    /*!
     * Set type of the list.
     *
     * \a t New value.
     */
    void setListType(ListType t);

    /*!
     * Returns preliminary state of the ordered list.
     */
    OrderedListPreState orderedListPreState() const;

    /*!
     * Set preliminary state of the ordered list.
     *
     * \a s New value.
     */
    void setOrderedListPreState(OrderedListPreState s);

    /*!
     * Returns start number of the ordered list.
     */
    int startNumber() const;

    /*!
     * Set start number of the ordered list.
     *
     * \a n New value.
     */
    void setStartNumber(int n);

    /*!
     * Returns whether this list item a task list item?
     */
    bool isTaskList() const;

    /*!
     * Set this list item to be a tsk list item.
     *
     * \a on New value.
     */
    void setTaskList(bool on = true);

    /*!
     * Returns whether this task list item checked?
     */
    bool isChecked() const;

    /*!
     * Set this task list item to be checked.
     *
     * \a on New value.
     */
    void setChecked(bool on = true);

    /*!
     * Returns service character position.
     */
    const WithPosition &delim() const;

    /*!
     * Set service character position.
     *
     * \a d New value.
     */
    void setDelim(const WithPosition &d);

    /*!
     * Returns position of the task list "checkbox" in Markdown.
     */
    const WithPosition &taskDelim() const;

    /*!
     * Set position of the task list "checkbox" in Markdown.
     *
     * \a d New value.
     */
    void setTaskDelim(const WithPosition &d);

    /*!
     * Returns starting symbol of list item.
     */
    ListItemSymbol symbol() const;

    /*!
     * Set starting symbol of list item.
     *
     * \a s Symbol.
     */
    void setSymbol(ListItemSymbol s);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

    /*!
     * Serialise start of line
     *
     * \a stream Stream.
     */
    void writeStartOfLine(QTextStream &stream) const override;

private:
    Q_DISABLE_COPY(ListItem)

    QScopedPointer<ListItemPrivate> m_d;
}; // class ListItem

//
// ListLooseness
//

/*!
 * \enum MD::ListLooseness
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief List looseness.
 *
 * \value Unknown Not set.
 * \value Loose Loose list.
 * \value Tight Tight list.
 */
enum class ListLooseness : int {
    Unknown = 0,
    Loose,
    Tight
}; // enum ListLooseness

//
// List
//

class ListPrivate;

/*!
 * \class MD::List
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief List.
 *
 * List in Markdown. This class is derived from MD::Block, but actually will has only
 * MD::ListItem as children.
 */
class MD4QT_EXPORT List final : public Block
{
public:
    /*!
     * Default constructor.
     */
    List();
    ~List() override;

    /*!
     * Clone this list.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns list's looseness.
     */
    ListLooseness looseness() const;

    /*!
     * Set list's looseness.
     *
     * \a l Looseness.
     */
    void setLooseness(ListLooseness l);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(List)

    QScopedPointer<ListPrivate> m_d;
}; // class List

//
// LinkBase
//

class LinkBasePrivate;

/*!
 * \class MD::LinkBase
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Base class for links.
 *
 * Base class for any links in Markdown, even images.
 *
 * \sa MD::Link, MD::Image.
 */
class MD4QT_EXPORT LinkBase : public ItemWithOpts
{
public:
    /*!
     * Default constructor.
     */
    LinkBase();
    ~LinkBase() override;

    /*!
     * Apply other base of link to this.
     *
     * \a other Value to apply.
     *
     * \a doc Parent of new item.
     */
    void applyLinkBase(const LinkBase &other,
                       Document *doc = nullptr);

    /*!
     * \typealias MD::LinkBase::ParagraphSharedPointer
     *
     * Type of a smart pointer to link's description.
     */
    using ParagraphSharedPointer = QSharedPointer<Paragraph>;

    /*!
     * Returns URL of the link.
     */
    const QString &url() const;

    /*!
     * Set URL of the link.
     *
     * \a u New value.
     */
    void setUrl(const QString &u);

    /*!
     * Returns title of the link.
     */
    const QString &title() const;

    /*!
     * Set title of the link.
     *
     * \a t New value.
     */
    void setTitle(const QString &t);

    /*!
     * Returns not parsed text of link's description.
     */
    const QString &text() const;

    /*!
     * Set not parsed text of link's description.
     *
     * \a t New value.
     */
    void setText(const QString &t);

    /*!
     * Returns whether this link empty?
     */
    bool isEmpty() const;

    /*!
     * Returns pointer to parsed text of link's description.
     */
    ParagraphSharedPointer p() const;

    /*!
     * Set pointer to parsed text of link's description.
     *
     * \a v New value.
     */
    void setP(ParagraphSharedPointer v);

    /*!
     * Returns position of link's desciption.
     */
    const WithPosition &textPos() const;

    /*!
     * Set position of link's description.
     *
     * \a pos New value.
     */
    void setTextPos(const WithPosition &pos);

    /*!
     * Returns position of URL.
     */
    const WithPosition &urlPos() const;

    /*!
     * Set position of URL.
     *
     * \a pos New value.
     */
    void setUrlPos(const WithPosition &pos);

    /*!
     * Returns Markdown content of whole link.
     */
    const QString &markdownContent() const;

    /*!
     * Set Markdown content of whole link.
     *
     * \a md Markdown content.
     */
    void setMarkdownContent(const QString &md);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(LinkBase)

    QScopedPointer<LinkBasePrivate> m_d;
}; // class LinkBase

//
// Image
//

class ImagePrivate;

/*!
 * \class MD::Image
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Image.
 *
 * Image in Markdown.
 */
class MD4QT_EXPORT Image final : public LinkBase
{
public:
    /*!
     * Default constructor.
     */
    Image();
    ~Image() override;

    /*!
     * Clone this image.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

private:
    Q_DISABLE_COPY(Image)

    QScopedPointer<ImagePrivate> m_d;
}; // class Image

//
// Link
//

class LinkPrivate;

/*!
 * \class MD::Link
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Link.
 *
 * Link in Markdown. Doesn't matter what kind of link it is - autolink, shortcut link,
 * GitHub flavored Markdown autolinks, all links will be stored in the document with this item.
 */
class MD4QT_EXPORT Link final : public LinkBase
{
public:
    /*!
     * Default constructor.
     */
    Link();

    /*!
     * Clone this link.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    ~Link() override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * \typealias MD::Link::ImageSharedPointer
     *
     * Type of a smart pointer to image.
     */
    using ImageSharedPointer = QSharedPointer<Image>;

    /*!
     * Returns image of the link.
     */
    ImageSharedPointer img() const;

    /*!
     * Set image of the link.
     *
     * \a i New value.
     */
    void setImg(ImageSharedPointer i);

private:
    Q_DISABLE_COPY(Link)

    QScopedPointer<LinkPrivate> m_d;
}; // class Link

//
// FensedCodeSymbol
//

/*!
 * \enum MD::FensedCodeSymbol
 * \inmodule md4qt
 * \relates md4qt/doc.h
 *
 * \brief Fensed code symbol.
 *
 * \value Unknown Not set.
 * \value Backtick Backtick.
 * \value Tilde Tilde.
 */
enum class FensedCodeSymbol : int {
    Unknown = 0,
    Backtick,
    Tilde
}; // enum FensedCodeSymbol

//
// Code
//

class CodePrivate;

/*!
 * \class MD::Code
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Code.
 *
 * Block of code in Markdown. Used not only for fenced code blocks, indented code blocks, but
 * for code spans too.
 */
class MD4QT_EXPORT Code : public ItemWithOpts
{
public:
    /*!
     * Initializing constructor.
     *
     * \a t Code's text.
     *
     * \a fensedCode Whether this code is a fensed code block.
     *
     * \a inl Whether this code is an inline code.
     */
    Code(const QString &t,
         bool fensedCode,
         bool inl);
    ~Code() override;

    /*!
     * Apply other code to this.
     *
     * \a other Value to apply.
     */
    void applyCode(const Code &other);

    /*!
     * Clone this code.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns content of the code.
     */
    const QString &text() const;

    /*!
     * Set content of the code.
     *
     * \a t New value.
     */
    void setText(const QString &t);

    /*!
     * Returns whether this code inline?
     */
    bool isInline() const;

    /*!
     * Set this code to be inline.
     *
     * \a on New value.
     */
    void setInline(bool on = true);

    /*!
     * Returns syntax of the fensed code block.
     */
    const QString &syntax() const;

    /*!
     * Set syntax of the fensed code block.
     *
     * \a s New value.
     */
    void setSyntax(const QString &s);

    /*!
     * Returns position of the syntax of the fensed code block.
     */
    const WithPosition &syntaxPos() const;

    /*!
     * Set position of the syntax of the fensed code block.
     *
     * \a p New value.
     */
    void setSyntaxPos(const WithPosition &p);

    /*!
     * Returns position of the start service characters.
     */
    const WithPosition &startDelim() const;

    /*!
     * Set position of the start service characters.
     *
     * \a d New value.
     */
    void setStartDelim(const WithPosition &d);

    /*!
     * Returns position of the ending service characters.
     */
    const WithPosition &endDelim() const;

    /*!
     * Set position of the ending service characters.
     *
     * \a d New value.
     */
    void setEndDelim(const WithPosition &d);

    /*!
     * Returns whether this a fensed code block?
     */
    bool isFensedCode() const;

    /*!
     * Set this code block to be a fensed code block.
     *
     * \a on New value.
     */
    void setFensedCode(bool on = true);

    /*!
     * Returns original Markdown content.
     */
    const QString &markdownContent() const;

    /*!
     * Set original Markdown content.
     *
     * \a v New value.
     */
    void setMarkdownContent(const QString &v);

    /*!
     * Returns fensed code symbol.
     */
    FensedCodeSymbol fensedCodeSymbol() const;

    /*!
     * Set fensed code symbol.
     *
     * \a s Symbol.
     */
    void setFensedCodeSymbol(FensedCodeSymbol s);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Code)

    QScopedPointer<CodePrivate> m_d;
}; // class Code

//
// Math
//

class MathPrivate;

/*!
 * \class MD::Math
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief LaTeX math expression.
 *
 * LaTeX math expression in Markdown.
 */
class MD4QT_EXPORT Math final : public Code
{
public:
    /*!
     * Default constructor.
     */
    Math();
    ~Math() override;

    /*!
     * Clone this LaTeX math expression.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns content.
     */
    const QString &expr() const;

    /*!
     * Set content.
     *
     * \a e New value.
     */
    void setExpr(const QString &e);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Math)

    QScopedPointer<MathPrivate> m_d;
}; // class Math

//
// TableCell
//

class TableCellPrivate;

/*!
 * \class MD::TableCell
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Table cell.
 *
 * Block of items in table cell in GitHub flavored Markdown tables.
 *
 * \sa MD::TableRow, MD::Table.
 */
class MD4QT_EXPORT TableCell final : public Block
{
public:
    /*!
     * Default constructor.
     */
    TableCell();
    ~TableCell() override;

    /*!
     * Clone this table cell.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(TableCell)

    QScopedPointer<TableCellPrivate> m_d;
}; // class TableCell

//
// TableRow
//

class TableRowPrivate;

/*!
 * \class MD::TableRow
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Table row.
 *
 * Row of table cells in GitHub flavored Markdown tables.
 *
 * \sa MD::TableCell, MD::Table.
 */
class MD4QT_EXPORT TableRow final : public Item
{
public:
    /*!
     * Default constructor.
     */
    TableRow();
    ~TableRow() override;

    /*!
     * Clone this table row.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * \typealias MD::TableRow::TableCellSharedPointer
     *
     * Type of a smart pointer to table cell.
     */
    using TableCellSharedPointer = QSharedPointer<TableCell>;
    /*!
     * \typealias MD::TableRow::Cells
     *
     * Type of a list of table cells.
     */
    using Cells = QVector<TableCellSharedPointer>;

    /*!
     * Returns list of cells.
     */
    const Cells &cells() const;

    /*!
     * Set list of cells.
     *
     * \a c Cells.
     */
    void setCells(const Cells &c);

    /*!
     * Append cell.
     *
     * \a c New value.
     */
    void appendCell(TableCellSharedPointer c);

    /*!
     * Returns whether this row empty?
     */
    bool isEmpty() const;

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(TableRow)

    QScopedPointer<TableRowPrivate> m_d;
}; // class TableRow

//
// Table
//

class TablePrivate;

/*!
 * \class MD::Table
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Table.
 *
 * GitHub flavored Markdown table.
 *
 * \sa MD::TableCell, MD::TableRow.
 */
class MD4QT_EXPORT Table final : public Item
{
public:
    /*!
     * Default constructor.
     */
    Table();
    ~Table() override;

    /*!
     * Clone this table.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * \typealias MD::Table::TableRowSharedPointer
     *
     * Type of a smart pointer to table row.
     */
    using TableRowSharedPointer = QSharedPointer<TableRow>;
    /*!
     * \typealias MD::Table::Rows
     *
     * Type of list of rows.
     */
    using Rows = QVector<TableRowSharedPointer>;

    /*!
     * Returns list of rows.
     */
    const Rows &rows() const;

    /*!
     * Set list of rows.
     *
     * \a r Rows.
     */
    void setRows(Rows &r);

    /*!
     * Append row.
     *
     * \a r New value.
     */
    void appendRow(TableRowSharedPointer r);

    /*!
     * \enum MD::Table::Alignment
     * \inmodule md4qt
     *
     * Alignment.
     *
     * \value AlignLeft Left.
     * \value AlignRight Right.
     * \value AlignCenter Center.
     */
    enum Alignment {
        AlignLeft,
        AlignRight,
        AlignCenter
    }; // enum Alignmnet.

    /*!
     * \typealias MD::Table::ColumnsAlignments
     *
     * Type of list alignments.
     */
    using ColumnsAlignments = QVector<Alignment>;

    /*!
     * Returns alignment of the given column.
     *
     * \a idx Index.
     */
    Alignment columnAlignment(int idx) const;

    /*!
     * Set alignment of the given column.
     *
     * \a idx Index.
     *
     * \a a New value.
     */
    void setColumnAlignment(int idx,
                            Alignment a);

    /*!
     * Returns count of columns.
     */
    int columnsCount() const;

    /*!
     * Returns whether this table empty?
     */
    bool isEmpty() const;

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Table)

    QScopedPointer<TablePrivate> m_d;
}; // class Table

//
// FootnoteRef
//

class FootnoteRefPrivate;

/*!
 * \class MD::FootnoteRef
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Footnote reference.
 *
 * Inline footnote reference in MD::Paragraph. Ususally renders as
 * superscript number.
 */
class MD4QT_EXPORT FootnoteRef final : public Text
{
public:
    /*!
     * Initializing constructor.
     *
     * \a i ID.
     */
    explicit FootnoteRef(const QString &i);
    ~FootnoteRef() override;

    /*!
     * Clone this footnote reference.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns ID of footnote reference.
     */
    const QString &id() const;

    /*!
     * Set ID of footnote reference.
     *
     * \a i ID.
     */
    void setId(const QString &i);

    /*!
     * Returns position of ID.
     */
    const WithPosition &idPos() const;

    /*!
     * Set position of ID.
     *
     * \a pos Position.
     */
    void setIdPos(const WithPosition &pos);

    /*!
     * Returns Markdown content of whole link.
     */
    const QString &markdownContent() const;

    /*!
     * Set Markdown content of whole link.
     *
     * \a md Markdown content.
     */
    void setMarkdownContent(const QString &md);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(FootnoteRef)

    QScopedPointer<FootnoteRefPrivate> m_d;
}; // class FootnoteRef

//
// Footnote
//

class FootnotePrivate;

/*!
 * \class MD::Footnote
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Footnote.
 *
 * Footnote block in Markdown.
 */
class MD4QT_EXPORT Footnote final : public Block
{
public:
    /*!
     * Default constructor.
     */
    Footnote();
    ~Footnote() override;

    /*!
     * Clone this footnote.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Returns position of ID.
     */
    const WithPosition &idPos() const;

    /*!
     * Set position of ID.
     *
     * \a pos Position.
     */
    void setIdPos(const WithPosition &pos);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

    /*!
     * Serialise start of line
     *
     * \a stream Stream.
     */
    void writeStartOfLine(QTextStream &stream) const override;

private:
    Q_DISABLE_COPY(Footnote)

    QScopedPointer<FootnotePrivate> m_d;
}; // class Footnote

//
// Document
//

class DocumentPrivate;

/*!
 * \class MD::Document
 * \inmodule md4qt
 * \inheaderfile md4qt/doc.h
 *
 * \brief Document.
 *
 * Markdown document.
 */
class MD4QT_EXPORT Document final : public Block
{
public:
    /*!
     * Default constructor.
     */
    Document();
    ~Document() override;

    /*!
     * Returns type of the item.
     */
    ItemType type() const override;

    /*!
     * Clone this document.
     *
     * \a doc Parent of new item.
     */
    Item::SharedPointer clone(Document *doc = nullptr) const override;

    /*!
     * \typealias MD::Document::FootnoteSharedPointer
     *
     * Type of a smart pointer to footnote.
     */
    using FootnoteSharedPointer = QSharedPointer<Footnote>;

    struct FootnoteWithLabelPrivate;

    /*!
     * \class MD::Document::FootnoteWithLabel
     * \inmodule md4qt
     *
     * Footnote with its original label.
     */
    struct MD4QT_EXPORT FootnoteWithLabel {
        FootnoteWithLabel();
        FootnoteWithLabel(const QString &label,
                          FootnoteSharedPointer f);
        ~FootnoteWithLabel();

        FootnoteWithLabel(const FootnoteWithLabel &other);
        FootnoteWithLabel &operator=(const FootnoteWithLabel &other);
        /*!
         * Returns pointer to footnote.
         */
        FootnoteSharedPointer footnote() const;
        /*!
         * Returns original label (as was in Markdown).
         */
        const QString &originalLabel() const;

    private:
        QScopedPointer<FootnoteWithLabelPrivate> m_d;
    }; // struct FootnoteWithLabel
    /*!
     * \typealias MD::Document::Footnotes
     *
     * Type of a map of footnotes.
     */
    using Footnotes = QMap<QString, FootnoteWithLabel>;

    /*!
     * Returns map of footnotes.
     */
    const Footnotes &footnotesMap() const;

    /*!
     * Set map of footnotes.
     *
     * \a f Map of footnotes.
     */
    void setFootnotesMap(const Footnotes &f);

    /*!
     * Insert footnote with the give ID.
     *
     * \a id ID.
     *
     * \a originalLabel Original label.
     *
     * \a fn Footnote.
     */
    void insertFootnote(const QString &id,
                        const QString &originalLabel,
                        FootnoteSharedPointer fn);

    /*!
     * \typealias MD::Document::LinkSharedPointer
     *
     * Type of a smart pointer to link.
     */
    using LinkSharedPointer = QSharedPointer<Link>;
    /*!
     * \typealias MD::Document::LabeledLinks
     *
     * Type of a map of shortcut links.
     */
    using LabeledLinks = QMap<QString, LinkSharedPointer>;

    /*!
     * Returns map of shortcut links.
     */
    const LabeledLinks &labeledLinks() const;

    /*!
     * Set map of shortcut links.
     *
     * \a l Map of labeled links.
     */
    void setLabeledLinks(const LabeledLinks &l);

    /*!
     * Insert shortcut link with the given label.
     *
     * \a label Label.
     *
     * \a lnk Link.
     */
    void insertLabeledLink(const QString &label,
                           LinkSharedPointer lnk);

    /*!
     * \typealias MD::Document::HeadingSharedPointer
     *
     * Type of a smart pointer to heading.
     */
    using HeadingSharedPointer = QSharedPointer<Heading>;
    /*!
     * \typealias MD::Document::LabeledHeadings
     *
     * Type of a map of headings.
     */
    using LabeledHeadings = QMap<QString, HeadingSharedPointer>;

    /*!
     * Returns map of headings.
     */
    const LabeledHeadings &labeledHeadings() const;

    /*!
     * Set map of headings.
     *
     * \a h Labeled headings.
     */
    void setLabeledHeadings(const LabeledHeadings &h);

    /*!
     * Insert heading with the given label.
     *
     * \a label Label.
     *
     * \a h Heading.
     */
    void insertLabeledHeading(const QString &label,
                              HeadingSharedPointer h);

    /*!
     * \typealias MD::Document::AuxLabelsMap
     *
     * Type of an auxiliary map of labels for headings. Usually it's not needed for user
     * but serves for resolving of conflict of the headings with the same content.
     */
    using AuxLabelsMap = QMap<QString, QMap<QString, qsizetype>>;

    /*!
     * Returns auxiliary map for resolving headings' ids labels.
     */
    const AuxLabelsMap &auxLabelsMap() const;

    /*!
     * Set auxiliary map for resolving headings' ids labels.
     *
     * \a m Auxiliary map for resolving headings' ids labels.
     */
    void setAuxLabelsMap(const AuxLabelsMap &m);

    /*!
     * Insert auxiliary label.
     *
     * \a label Label.
     *
     * \a path Path.
     */
    void insertAuxLabel(const QString &label,
                        const QString &path);

    /*!
     * Returns auxiliary label current counter.
     *
     * \a label Label.
     *
     * \a path Path.
     */
    qsizetype getAuxLabelCounter(const QString &label,
                                 const QString &path);

    /*!
     * Increment auxiliary label counter.
     *
     * \a label Label.
     *
     * \a path Path.
     */
    void incrementAuxLabelCounter(const QString &label,
                                  const QString &path);

    /*!
     * Serialise item into Markdown.
     *
     * \a stream Stream.
     *
     * \a helper Serialisation helper.
     */
    void write(QTextStream &stream,
               SerialiseHelper *helper) const override;

private:
    Q_DISABLE_COPY(Document)

    QScopedPointer<DocumentPrivate> m_d;
}; // class Document;

} /* namespace MD */

#endif // MD4QT_MD_DOC_H_INCLUDED
