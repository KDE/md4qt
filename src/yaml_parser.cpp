/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "yaml_parser.h"
#include "text_stream.h"
#include "utils.h"

namespace MD
{

static const QString s_startString = QStringLiteral("---");
static const QString s_endString = QStringLiteral("...");

//
// YAMLHeader
//

class YAMLHeaderPrivate
{
public:
    /*
     * YAML content.
     */
    QString m_yaml;
    /*
     * Start delimiter of YAML block.
     */
    WithPosition m_startDelim;
    /*
     * End delimitier of YAML block.
     */
    WithPosition m_endDelim;
};

YAMLHeader::YAMLHeader()
    : m_d(new YAMLHeaderPrivate)
{
}

YAMLHeader::~YAMLHeader() = default;

ItemType YAMLHeader::type() const
{
    return ItemType::YamlHeader;
}

const QString &YAMLHeader::yaml() const
{
    return m_d->m_yaml;
}

void YAMLHeader::setYaml(const QString &y)
{
    m_d->m_yaml = y;
}

const WithPosition &YAMLHeader::startDelim() const
{
    return m_d->m_startDelim;
}

void YAMLHeader::setStartDelim(const WithPosition &p)
{
    m_d->m_startDelim = p;
}

const WithPosition &YAMLHeader::endDelim() const
{
    return m_d->m_endDelim;
}

void YAMLHeader::setEndDelim(const WithPosition &p)
{
    m_d->m_endDelim = p;
}

QSharedPointer<Item> YAMLHeader::clone(Document *doc) const
{
    Q_UNUSED(doc)

    auto h = QSharedPointer<YAMLHeader>::create();
    h->applyPositions(*this);
    h->setYaml(yaml());
    h->setStartDelim(startDelim());
    h->setEndDelim(endDelim());

    return h;
}

void YAMLHeader::write(QTextStream &stream,
                       SerialiseHelper *helper) const
{
    stream << s_startString << s_newLineChar;

    writeMultiline(yaml(), stream, helper);

    stream << s_newLineChar << s_startString;
}

//
// YAMLParser
//

class YAMLParserPrivate
{
public:
    QSharedPointer<YAMLHeader> m_yaml;
};

YAMLParser::YAMLParser(Parser *parser)
    : BlockParser(parser)
    , m_d(new YAMLParserPrivate)
{
}

YAMLParser::~YAMLParser() = default;

BlockState YAMLParser::check(Line &currentLine,
                             TextStream &stream,
                             QSharedPointer<Document>,
                             Context &,
                             const QString &,
                             const QString &,
                             bool checkWithoutProcessing)
{
    const auto sState = stream.currentState();
    const auto lState = currentLine.currentState();

    skipSpaces(currentLine);

    if (currentLine.view().trimmed() == s_startString && currentLine.position() == 0 && lState.pos() == 0) {
        if (currentLine.lineNumber() != 0) {
            auto line = stream.moveTo(0);

            while (line.lineNumber() < currentLine.lineNumber()) {
                if (!isEmptyLine(line)) {
                    stream.restoreState(&sState);
                    currentLine = stream.currentLine();
                    currentLine.restoreState(&lState);

                    return BlockState::None;
                }

                line = stream.readLine();
            }
        }

        while (!stream.atEnd()) {
            currentLine = stream.readLine();
            const auto str = currentLine.view().trimmed();

            const auto tmpState = currentLine.currentState();
            skipSpaces(currentLine);
            const auto ns = currentLine.position();
            currentLine.restoreState(&tmpState);

            if ((str == s_startString || str == s_endString) && currentLine.position() == 0 && ns == 0) {
                if (checkWithoutProcessing) {
                    stream.restoreState(&sState);
                    currentLine = stream.currentLine();
                    currentLine.restoreState(&lState);
                } else {
                    currentLine.skip();
                }

                return BlockState::Stop;
            }
        }
    }

    stream.restoreState(&sState);
    currentLine = stream.currentLine();
    currentLine.restoreState(&lState);

    return BlockState::None;
}

BlockState YAMLParser::continueCheck(Line &,
                                     TextStream &,
                                     QSharedPointer<Document>,
                                     Context &,
                                     const QString &,
                                     const QString &)
{
    return BlockState::None;
}

BlockState YAMLParser::process(Line &currentLine,
                               TextStream &,
                               QSharedPointer<Document>,
                               QSharedPointer<Block> parent,
                               Context &ctx,
                               const QString &,
                               const QString &,
                               QStringList &)
{
    if (!m_d->m_yaml) {
        if (isEmptyLine(currentLine)) {
            currentLine.skip();

            return BlockState::NotStartedYet;
        }

        m_d->m_yaml = QSharedPointer<YAMLHeader>::create();
        m_d->m_yaml->setStartColumn(currentLine.position());
        m_d->m_yaml->setStartLine(currentLine.lineNumber());

        m_d->m_yaml->setStartDelim(
            {currentLine.position(), currentLine.lineNumber(), currentLine.length() - 1, currentLine.lineNumber()});
        parent->appendItem(m_d->m_yaml);
        ctx.setItem(m_d->m_yaml.get());

        return BlockState::Continue;
    } else {
        const auto str = currentLine.view().trimmed();

        if (str == s_startString || str == s_endString) {
            m_d->m_yaml->setEndDelim(
                {currentLine.position(), currentLine.lineNumber(), currentLine.length() - 1, currentLine.lineNumber()});
            m_d->m_yaml->setEndColumn(currentLine.length() - 1);
            m_d->m_yaml->setEndLine(currentLine.lineNumber());

            currentLine.skip();

            return BlockState::Stop;
        }

        QString yaml;

        if (!m_d->m_yaml->yaml().isEmpty()) {
            yaml.append(s_newLineChar);
        }

        yaml.append(currentLine.slicedCopy(0));

        m_d->m_yaml->setYaml(m_d->m_yaml->yaml() + yaml);

        return BlockState::Continue;
    }
}

void YAMLParser::reset(Context &)
{
    resetOnAllContexts();
}

void YAMLParser::resetOnAllContexts()
{
    m_d->m_yaml.reset();
}

bool YAMLParser::mayBreakParagraph(Line &,
                                   TextStream &,
                                   QSharedPointer<Document>,
                                   Context &) const
{
    return false;
}

} /* namespace MD */
