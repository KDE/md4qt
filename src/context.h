/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

#ifndef MD4QT_MD_CONTEXT_H_INCLUDED
#define MD4QT_MD_CONTEXT_H_INCLUDED

// md4qt include.
#include "doc.h"
#include "md4qt_export.h"
#include "text_stream.h"

// C++ include.
#include <memory>

/*!
 * \headerfile md4qt/context.h
 * \inmodule md4qt
 * \title Parsing Context
 * \brief Implementation of parsing context.
 */

namespace MD
{

class BlockParser;
class ContextPrivate;

/*!
 * \class MD::Context
 * \inmodule md4qt
 * \inheaderfile md4qt/context.h
 *
 * \brief Parsing context.
 *
 * Auxiliary class for parsing process.
 */
class MD4QT_EXPORT Context final
{
public:
    explicit Context(Context *prnt = nullptr);
    ~Context();

    Context &operator=(const Context &other);
    Context(const Context &other);

    Context(Context &&other) noexcept;
    Context &operator=(Context &&other) noexcept;

    /*!
     * Returns parent contex.
     */
    Context *parent() const;

    /*!
     * \typealias MD::Context::Children
     * \inmodule md4qt
     *
     * \brief Type of queue of children.
     */
    using Children = QQueue<Context>;

    /*!
     * \typealias MD::Context::ChildIndents
     * \inmodule md4qt
     *
     * \brief Type of list of child indents.
     */
    using ChildIndents = QVector<std::pair<qsizetype, QChar>>;

    /*!
     * \typealias MD::Context::ChildLists
     * \inmodule md4qt
     *
     * \brief Type of list of child lists.
     */
    using ChildLists = QVector<QSharedPointer<List>>;

    /*!
     * \typealias MD::Context::LineInfo
     * \inmodule md4qt
     *
     * \brief Type hash of line informations.
     */
    using LineInfo = QHash<qsizetype, Line::State>;

    /*!
     * Returns block parser of this context.
     */
    BlockParser *block() const;

    /*!
     * Set block parser.
     *
     * \a b Pointer to block.
     */
    void setBlock(BlockParser *b);

    /*!
     * Push context.
     *
     * \a ctx Context.
     */
    void pushChild(const Context &ctx);

    /*!
     * Pop context.
     */
    void popChild();

    /*!
     * Pop bottom context.
     */
    void popBottomChild();

    /*!
     * Returns top context.
     */
    Context &topChild();

    /*!
     * Returns bottom context.
     */
    Context &bottomChild();

    /*!
     * Returns context at the given position.
     *
     * \a pos Position in queue.
     */
    Context &childAt(qsizetype pos);

    /*!
     * Remove all children.
     */
    void clearChildren();

    /*!
     * Returns child contexts.
     */
    const Children &children() const;

    /*!
     * Return whether this context did not process one child ever.
     */
    bool wasNotProcessedEver() const;

    /*!
     * Returns current indent column. Has a sense in lists, for example.
     */
    qsizetype indentColumn() const;

    /*!
     * Set current indent column.
     *
     * \a i Indent.
     */
    void setIndentColumn(qsizetype i);

    /*!
     * Returns whether any child indent is set.
     */
    bool hasChildIndents() const;

    /*!
     * Returns child indents.
     */
    ChildIndents &childIndents();

    /*!
     * Returns child indents.
     */
    const ChildIndents &childIndents() const;

    /*!
     * Returns indent column for the first children.
     */
    qsizetype firstChildIndent() const;

    /*!
     * Returns indent column for the last children.
     */
    qsizetype lastChildIndent() const;

    /*!
     * Returns max available indent, checking in children and all parents.
     */
    qsizetype maxAvailableIndent() const;

    /*!
     * Returns indents nesting level.
     */
    qsizetype indentsNestingLevel() const;

    /*!
     * Append indentColumn to child indents.
     *
     * \a i Indent.
     *
     * \a d Delimiter.
     */
    void appendChildIndent(qsizetype i,
                           const QChar &d = QChar());

    /*!
     * Remove all indents greater then given.
     *
     * \a sc Count of spaces before.
     *
     * \a removeAdditional Means that list with first deletable indent should be deleted too.
     */
    void clearChildIndents(qsizetype sc,
                           bool removeAdditional);

    /*!
     * Returns lists.
     */
    ChildLists &lists();

    /*!
     * Returns lists.
     */
    const ChildLists &lists() const;

    /*!
     * Returns whether most nested front child is lazy.
     *
     * \a lineNumber Line number.
     */
    bool isLazyLine(qsizetype lineNumber) const;

    /*!
     * Mark line with the given line number as lazy.
     *
     * \a lineNumber Line number.
     */
    void appendLazyInfo(qsizetype lineNumber);

    /*!
     * Apply settings for child context.
     *
     * \a ctx Context.
     *
     * \a updateNestingLevel Should nesting level be updated?
     */
    void applyParentContext(Context &ctx,
                            bool updateNestingLevel = true);

    /*!
     * Update parent context for all children.
     */
    void updateParentContextForAllChildren();

    /*!
     * Return information about all lines.
     */
    const LineInfo &lineInfo() const;

    /*!
     * Merge information about lines.
     *
     * \a other Line info.
     */
    void mergeLineInfo(const LineInfo &other);

    /*!
     * Add information about line of this block.
     *
     * \a lineNumber Line number.
     *
     * \a state State.
     */
    void appendLineInfo(qsizetype lineNumber,
                        const Line::State &state);

    /*!
     * Returns start position of this block on line.
     *
     * \a lineNumber Line number.
     */
    Line::State startPos(qsizetype lineNumber) const;

    /*!
     * Update start position of the line.
     *
     * \a lineNumber Line number.
     *
     * \a pos Position.
     */
    void updateStartPos(qsizetype lineNumber,
                        qsizetype pos);

    /*!
     * Returns the number of the first line of the block.
     */
    qsizetype firstLineNumber() const;

    /*!
     * Set the number of the first line of the block.
     *
     * \a number Line number.
     */
    void setFirstLineNumber(qsizetype number);

    /*!
     * Returns the number of the last line of the block.
     */
    qsizetype lastLineNumber() const;

    /*!
     * Set the number of the last line of the block.
     *
     * \a number Line number.
     */
    void setLastLineNumber(qsizetype number);

    /*!
     * Returns top parent context.
     */
    Context &topContext();

    /*!
     * Returns most nested child context.
     */
    Context &mostNestedChild();

    /*!
     * Returns list delimiter for the given indent.
     *
     * \a indent Indent.
     */
    QChar listDelim(qsizetype indent) const;

    /*!
     * Set top list delimiter.
     *
     * \a d Delimiter.
     */
    void setTopListDelim(QChar d);

    /*!
     * Returns whether this context is not determined as finished. \sa MD::BlockState::Discard, MD::BlockquoteParser,
     * MD::TableParser.
     */
    bool isNotFinished() const;

    /*!
     * Set not yet finished flag.
     *
     * \a on State flag.
     */
    void setNotFinished(bool on = true);

    /*!
     * Returns whether this context should be discarded. \sa MD::BlockState::Discard, MD::BlockquoteParser,
     * MD::TableParser.
     */
    bool isDiscardForced() const;

    /*!
     * Set this context to be discarded.
     *
     * \a on State flag.
     */
    void setDiscardForced(bool on = true);

    /*!
     * Set to not consider indents in MD::Context::indentForCheck() method.
     *
     * \a on State flag.
     */
    void setDontConsiderIndents(bool on = true);

    /*!
     * Returns actual at this time indent for MD::BlockParser::check() method.
     *
     * \a skipChildren Should child indents be considered?
     */
    qsizetype indentColumnForCheck(bool skipChildren) const;

    /*!
     * Returns whether the given column is in range.
     *
     * \a column Column.
     */
    bool isInIndent(qsizetype column) const;

    /*!
     * Returns item in the document for this context.
     */
    Item *item() const;

    /*!
     * Set item in the document for this context.
     *
     * \a i Item.
     */
    void setItem(Item *i);

    /*!
     * Returns nesting level of the context (used in lists parsing).
     */
    int nestingLevel() const;

    /*!
     * Set nesting level of the context (used in lists parsing).
     *
     * \a l Level.
     *
     * \a updateSerialNumber Should the serial number be updated?
     */
    void setNestingLevel(int l,
                         bool updateSerialNumber = false);

    /*!
     * Returns serial number of dummy parent context (used in lists).
     *
     * In lists children are all have one parent - context of the list,
     * and to determine different list items this number is used.
     *
     * Every list item has its own unique serial number, and any context
     * that belongs to the list item has serial number of that list item.
     */
    int serialNumber() const;

    /*!
     * Set serial number of dummy parent context (used in lists).
     *
     * \a n Serial number.
     *
     * \sa serialNumber()
     */
    void setSerialNumber(int n);

private:
    void updateChildrenParent();

    std::unique_ptr<ContextPrivate> m_d;
}; // class Context

} /* namespace MD */

#endif // MD4QT_MD_CONTEXT_H_INCLUDED
