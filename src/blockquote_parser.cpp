/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "blockquote_parser.h"
#include "constants.h"
#include "utils.h"

// Qt include.
#include <QHash>

namespace MD
{

class BlockquoteParserPrivate
{
public:
    QHash<const Context *, QSharedPointer<Blockquote>> m_quotes;
};

BlockquoteParser::BlockquoteParser(Parser *parser)
    : BlockParser(parser)
    , m_d(new BlockquoteParserPrivate)
{
}

BlockquoteParser::~BlockquoteParser() = default;

void BlockquoteParser::processGreaterSign(Line &currentLine,
                                          Context &ctx)
{
    auto column = currentLine.column();

    if (currentLine.nextChar().isSpace()) {
        ++column;
        currentLine.nextChar();
    }

    ctx.appendChildIndent(indentFromColumn(column));
}

bool BlockquoteParser::isBlockquote(Line &currentLine,
                                    const Context &ctx) const
{
    const auto st = currentLine.currentState();
    skipSpaces(currentLine);

    const auto res = (ctx.isInIndent(currentLine.column()) && currentLine.currentChar() == s_greaterSignChar);

    if (!res) {
        currentLine.restoreState(&st);
    }

    return res;
}

bool BlockquoteParser::isBlockquoteOrLazyLine(Line &currentLine,
                                              const Context &ctx) const
{
    return (isBlockquote(currentLine, ctx) || ctx.isLazyLine(currentLine.lineNumber()));
}

BlockState BlockquoteParser::check(Line &currentLine,
                                   TextStream &,
                                   QSharedPointer<Document>,
                                   Context &ctx,
                                   const QString &,
                                   const QString &,
                                   bool checkWithoutProcessing)
{
    currentLine.saveState();

    if (isBlockquote(currentLine, ctx)) {
        if (!checkWithoutProcessing) {
            processGreaterSign(currentLine, ctx);
        } else {
            currentLine.restoreState();
        }

        return BlockState::Continue;
    } else {
        currentLine.restoreState();

        return BlockState::None;
    }
}

BlockState BlockquoteParser::continueCheck(Line &currentLine,
                                           TextStream &stream,
                                           QSharedPointer<Document> doc,
                                           Context &ctx,
                                           const QString &,
                                           const QString &)
{
    currentLine.saveState();

    if (isBlockquote(currentLine, ctx)) {
        if (currentLine.currentChar() == s_greaterSignChar) {
            processGreaterSign(currentLine, ctx);
        }

        return BlockState::Continue;
    } else if (isLazyContinuationLine(currentLine, stream, doc, ctx, false)) {
        ctx.appendLazyInfo(currentLine.lineNumber());

        return BlockState::Continue;
    } else {
        auto &nested = ctx.mostNestedChild();

        if (nested.isNotFinished() && nested.block() && nested.block()->isNotFinishedDiscardable()) {
            nested.setDiscardForced(true);
            nested.setNotFinished(false);

            return BlockState::Continue;
        }
    }

    currentLine.restoreState();

    return BlockState::Stop;
}

BlockState BlockquoteParser::process(Line &currentLine,
                                     TextStream &stream,
                                     QSharedPointer<Document> doc,
                                     QSharedPointer<Block> parent,
                                     Context &ctx,
                                     const QString &path,
                                     const QString &fileName,
                                     QStringList &linksToParse)
{
    if (isEmptyLine(currentLine) && !m_d->m_quotes.contains(&ctx)) {
        currentLine.skip();

        return BlockState::NotStartedYet;
    }

    currentLine.saveState();

    skipSpaces(currentLine);

    QSharedPointer<Blockquote> quote;

    if (!m_d->m_quotes.contains(&ctx)) {
        quote = QSharedPointer<Blockquote>::create();
        quote->setStartColumn(currentLine.position());
        quote->setStartLine(currentLine.lineNumber());
        parent->appendItem(quote);
        ctx.setItem(quote.get());
        m_d->m_quotes.insert(&ctx, quote);
    } else {
        quote = m_d->m_quotes[&ctx];
    }

    if (isBlockquoteOrLazyLine(currentLine, ctx)) {
        if (currentLine.currentChar() == s_greaterSignChar) {
            quote->appendDelim(
                {currentLine.column(), currentLine.lineNumber(), currentLine.column(), currentLine.lineNumber()});

            processGreaterSign(currentLine, ctx);
        }

        BlockParser::process(currentLine, stream, doc, quote, ctx, path, fileName, linksToParse);

        quote->setEndColumn(currentLine.length() - 1);
        quote->setEndLine(currentLine.lineNumber());

        return BlockState::Continue;
    } else {
        currentLine.restoreState();

        return BlockState::Stop;
    }
}

QSharedPointer<Block> BlockquoteParser::currentBlock(const Context &ctx) const
{
    return m_d->m_quotes.value(&ctx, nullptr);
}

void BlockquoteParser::reset(Context &ctx)
{
    if (m_d->m_quotes.contains(&ctx)) {
        m_d->m_quotes.remove(&ctx);
    }

    BlockParser::reset(ctx);

    ctx.childIndents().clear();
}

void BlockquoteParser::resetOnAllContexts()
{
    m_d->m_quotes.clear();
}

bool BlockquoteParser::mayBreakParagraph(Line &,
                                         TextStream &,
                                         QSharedPointer<Document>,
                                         Context &) const
{
    return true;
}

} /* namespace MD */
