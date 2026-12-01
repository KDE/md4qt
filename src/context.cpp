/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "context.h"
#include "utils.h"

// Qt include.
#include <QHash>
#include <QQueue>
#include <QSet>

// C++ include.
#include <algorithm>
#include <utility>

namespace MD
{

class ContextPrivate
{
public:
    ContextPrivate(Context *prnt)
        : m_parent(prnt)
    {
    }

    qsizetype m_indent = 0;
    qsizetype m_firstLineNumber = -1;
    qsizetype m_lastLineNumber = -1;
    int m_nestingLelel = 0;
    int m_serialNumber = 0;
    Context::Children m_children;
    Context::ChildLists m_lists;
    Context::ChildIndents m_childIndents;
    Context::LineInfo m_lines;
    QSet<qsizetype> m_lazy;
    Context *m_parent = nullptr;
    BlockParser *m_block = nullptr;
    Item *m_item = nullptr;
    QChar m_listDelimiter;
    bool m_isNotFinished = false;
    bool m_isDiscardForced = false;
    bool m_dontConsiderIndents = false;
    bool m_wasNotProcessedEver = true;
};

Context::Context(Context *prnt)
    : m_d(std::make_unique<ContextPrivate>(prnt))
{
}

Context::~Context() = default;

Context &Context::operator=(const Context &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<ContextPrivate>(*other.m_d);
        }

        updateChildrenParent();
    }

    return *this;
}

Context::Context(const Context &other)
    : m_d(std::make_unique<ContextPrivate>(*other.m_d))
{
    updateChildrenParent();
}

void Context::updateChildrenParent()
{
    if (!m_d) {
        return;
    }

    for (auto it = m_d->m_children.begin(), last = m_d->m_children.end(); it != last; ++it) {
        if (it->m_d) {
            it->m_d->m_parent = this;
        }
    }
}

Context::Context(Context &&other) noexcept
    : m_d(std::move(other.m_d))
{
    updateChildrenParent();
}

Context &Context::operator=(Context &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
        updateChildrenParent();
    }

    return *this;
}

Context *Context::parent() const
{
    return m_d->m_parent;
}

BlockParser *Context::block() const
{
    return m_d->m_block;
}

void Context::setBlock(BlockParser *b)
{
    m_d->m_block = b;
}

void Context::pushChild(const Context &ctx)
{
    m_d->m_children.enqueue(ctx);
}

void Context::popChild()
{
    m_d->m_wasNotProcessedEver = false;

    m_d->m_children.dequeue();
}

void Context::popBottomChild()
{
    m_d->m_children.pop_back();
}

Context &Context::topChild()
{
    return m_d->m_children.head();
}

Context &Context::bottomChild()
{
    return m_d->m_children.back();
}

Context &Context::childAt(qsizetype pos)
{
    return m_d->m_children[pos];
}

void Context::clearChildren()
{
    m_d->m_children.clear();
}

const Context::Children &Context::children() const
{
    return m_d->m_children;
}

bool Context::wasNotProcessedEver() const
{
    return m_d->m_wasNotProcessedEver;
}

qsizetype Context::indentColumn() const
{
    return (m_d->m_dontConsiderIndents ? 0 : m_d->m_indent);
}

void Context::setIndentColumn(qsizetype i)
{
    m_d->m_indent = i;
}

bool Context::hasChildIndents() const
{
    return !m_d->m_childIndents.isEmpty();
}

Context::ChildIndents &Context::childIndents()
{
    return m_d->m_childIndents;
}

const Context::ChildIndents &Context::childIndents() const
{
    return m_d->m_childIndents;
}

qsizetype Context::firstChildIndent() const
{
    return (hasChildIndents() ? m_d->m_childIndents.front().first + indentFromColumn(indentColumn()) : indentColumn());
}

qsizetype Context::lastChildIndent() const
{
    return (hasChildIndents() ? m_d->m_childIndents.back().first + indentFromColumn(indentColumn()) : indentColumn());
}

qsizetype Context::maxAvailableIndent() const
{
    return std::max(lastChildIndent(), (parent() ? parent()->lastChildIndent() : 0));
}

qsizetype Context::indentsNestingLevel() const
{
    return m_d->m_childIndents.size();
}

void Context::appendChildIndent(qsizetype i,
                                const QChar &d)
{
    const auto ci = i - (i ? 1 : 0) - indentFromColumn(indentColumn());

    m_d->m_childIndents.append(std::make_pair(ci, d));

    updateParentContextForAllChildren();
}

void Context::clearChildIndents(qsizetype sc,
                                bool removeAdditional)
{
    qsizetype count = 0;
    m_d->m_childIndents.removeIf([&sc, &count, this](const auto &v) {
        const auto will = v.first + indentFromColumn(this->indentColumn()) >= sc;

        if (will) {
            ++count;
        }

        return will;
    });

    if (!removeAdditional) {
        --count;
    }

    if (count > 0 && !m_d->m_lists.isEmpty()) {
        m_d->m_lists.remove(m_d->m_lists.size() - count, count);
    }
}

Context::ChildLists &Context::lists()
{
    return m_d->m_lists;
}

const Context::ChildLists &Context::lists() const
{
    return m_d->m_lists;
}

bool Context::isLazyLine(qsizetype lineNumber) const
{
    return (m_d->m_lazy.contains(lineNumber) ? true : (m_d->m_parent ? m_d->m_parent->isLazyLine(lineNumber) : false));
}

void Context::appendLazyInfo(qsizetype lineNumber)
{
    m_d->m_lazy.insert(lineNumber);
}

void Context::applyParentContext(Context &ctx,
                                 bool updateNestingLevel)
{
    setIndentColumn(ctx.lastChildIndent());

    if (updateNestingLevel) {
        setNestingLevel(ctx.children().isEmpty() ? ctx.nestingLevel() : ctx.children().back().nestingLevel());
        setSerialNumber(ctx.serialNumber());
    }

    m_d->m_parent = &ctx;
}

void Context::updateParentContextForAllChildren()
{
    for (auto it = m_d->m_children.begin(), last = m_d->m_children.end(); it != last; ++it) {
        it->applyParentContext(*this, false);
        it->updateParentContextForAllChildren();
    }
}

const Context::LineInfo &Context::lineInfo() const
{
    return m_d->m_lines;
}

void Context::mergeLineInfo(const LineInfo &other)
{
    m_d->m_lines.insert(other);
}

void Context::appendLineInfo(qsizetype lineNumber,
                             const Line::State &state)
{
    m_d->m_lines.insert(lineNumber, state);
}

Line::State Context::startPos(qsizetype lineNumber) const
{
    return m_d->m_lines.value(lineNumber, Line::State(-1, -1));
}

void Context::updateStartPos(qsizetype lineNumber,
                             qsizetype pos)
{
    if (m_d->m_lines.contains(lineNumber)) {
        m_d->m_lines[lineNumber].pos() = pos;
    }
}

qsizetype Context::firstLineNumber() const
{
    return m_d->m_firstLineNumber;
}

void Context::setFirstLineNumber(qsizetype number)
{
    m_d->m_firstLineNumber = number;
}

qsizetype Context::lastLineNumber() const
{
    return m_d->m_lastLineNumber;
}

void Context::setLastLineNumber(qsizetype number)
{
    m_d->m_lastLineNumber = number;
}

Context &Context::topContext()
{
    if (m_d->m_parent && m_d->m_parent->block()) {
        return m_d->m_parent->topContext();
    } else {
        return *this;
    }
}

Context &Context::mostNestedChild()
{
    if (!m_d->m_children.isEmpty() && m_d->m_children.back().block()) {
        auto it = std::find_if(m_d->m_children.rbegin(), m_d->m_children.rend(), [](const auto &c) {
            return (c.block() != nullptr);
        });

        if (it != m_d->m_children.rend()) {
            return it->mostNestedChild();
        }
    }

    return *this;
}

QChar Context::listDelim(qsizetype indent) const
{
    qsizetype idx = -1;

    for (qsizetype i = 0; i < m_d->m_childIndents.size(); ++i) {
        if (indentFromColumn(m_d->m_childIndents[i].first + indentFromColumn(indentColumn())) <= indent) {
            idx = i;
        }
    };

    return (idx != -1 && idx <= m_d->m_childIndents.size() - 2 ? m_d->m_childIndents[idx + 1].second
                                                               : (idx == -1 ? m_d->m_listDelimiter : QChar()));
}

void Context::setTopListDelim(QChar d)
{
    m_d->m_listDelimiter = d;
}

bool Context::isNotFinished() const
{
    return m_d->m_isNotFinished;
}

void Context::setNotFinished(bool on)
{
    m_d->m_isNotFinished = on;
}

bool Context::isDiscardForced() const
{
    return m_d->m_isDiscardForced;
}

void Context::setDiscardForced(bool on)
{
    m_d->m_isDiscardForced = on;
}

void Context::setDontConsiderIndents(bool on)
{
    m_d->m_dontConsiderIndents = on;
}

qsizetype Context::indentColumnForCheck(bool skipChildren) const
{
    return (m_d->m_dontConsiderIndents ? 0 : (skipChildren ? indentColumn() : lastChildIndent()));
}

bool Context::isInIndent(qsizetype column) const
{
    return (column - indentColumnForCheck(false) < 4
            && (column < indentFromColumn(indentColumn()) + 4
                || (hasChildIndents() ? column > firstChildIndent() : false)));
}

Item *Context::item() const
{
    return m_d->m_item;
}

void Context::setItem(Item *i)
{
    m_d->m_item = i;
}

int Context::nestingLevel() const
{
    return m_d->m_nestingLelel;
}

void Context::setNestingLevel(int l,
                              bool updateSerialNumber)
{
    if (updateSerialNumber) {
        if (parent()) {
            for (auto it = parent()->children().crbegin(), last = parent()->children().crend(); it != last; ++it) {
                if (it->nestingLevel() == l) {
                    setSerialNumber(it->serialNumber());

                    break;
                }
            }
        }
    }

    m_d->m_nestingLelel = l;
}

int Context::serialNumber() const
{
    return m_d->m_serialNumber;
}

void Context::setSerialNumber(int n)
{
    m_d->m_serialNumber = n;
}

} /* namespace MD */
