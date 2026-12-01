/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "algo.h"

namespace MD
{

namespace details
{

//
// AlgoVisitor
//

class AlgoVisitorPrivate
{
public:
    AlgoVisitorPrivate(unsigned int mnl,
                       const QVector<ItemType> &t,
                       ItemFunctor f)
        : m_maxNestingLevel(mnl)
        , m_types(t)
        , m_func(f)
    {
    }

    /*
     * Current nesting level, increments/decrements during walking through te document.
     */
    unsigned int m_currentNestingLevel = 0;
    /*
     * Maximum allowed nesting level.
     */
    unsigned int m_maxNestingLevel = 0;
    /*
     * List of types that should be processed.
     */
    const QVector<ItemType> &m_types;
    /*
     * Functor that will be invoked if all circumstances will be observed.
     */
    ItemFunctor m_func = {};
};

unsigned int &AlgoVisitor::currentNestingLevel()
{
    return m_d->m_currentNestingLevel;
}

unsigned int AlgoVisitor::currentNestingLevel() const
{
    return m_d->m_currentNestingLevel;
}

unsigned int &AlgoVisitor::maxNestingLevel()
{
    return m_d->m_maxNestingLevel;
}

unsigned int AlgoVisitor::maxNestingLevel() const
{
    return m_d->m_maxNestingLevel;
}

const QVector<ItemType> &AlgoVisitor::types() const
{
    return m_d->m_types;
}

ItemFunctor &AlgoVisitor::func()
{
    return m_d->m_func;
}

const ItemFunctor &AlgoVisitor::func() const
{
    return m_d->m_func;
}

AlgoVisitor::AlgoVisitor(unsigned int mnl,
                         const QVector<ItemType> &t,
                         ItemFunctor f)
    : m_d(new AlgoVisitorPrivate(mnl,
                                 t,
                                 f))
{
}

AlgoVisitor::~AlgoVisitor() = default;

void AlgoVisitor::walk(QSharedPointer<Document> doc)
{
    this->process(doc);

    onFootnotes(doc);
}

void AlgoVisitor::onAddLineEnding()
{
}

void AlgoVisitor::onUserDefined(Item *i)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(i->type())) {
        func()(i);
    }
}

void AlgoVisitor::onText(Text *t)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Text)) {
        func()(t);
    }
}

void AlgoVisitor::onMath(Math *m)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Math)) {
        func()(m);
    }
}

void AlgoVisitor::onLineBreak(LineBreak *l)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::LineBreak)) {
        func()(l);
    }
}

void AlgoVisitor::onParagraph(Paragraph *p,
                              bool,
                              bool skipOpeningWrap)
{
    Q_UNUSED(skipOpeningWrap)

    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Paragraph)) {
        func()(p);
    }

    if (inc.nextAllowed()) {
        Visitor::onParagraph(p, true, skipOpeningWrap);
    }
}

void AlgoVisitor::onHeading(Heading *h)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Heading)) {
        func()(h);
    }

    if (h->text() && !h->text()->isEmpty() && inc.nextAllowed()) {
        onParagraph(h->text().get(), true);
    }
}

void AlgoVisitor::onCode(Code *c)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Code)) {
        func()(c);
    }
}

void AlgoVisitor::onInlineCode(Code *c)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Code)) {
        func()(c);
    }
}

void AlgoVisitor::onBlockquote(Blockquote *b)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Blockquote)) {
        func()(b);
    }

    if (inc.nextAllowed()) {
        Visitor::onBlockquote(b);
    }
}

void AlgoVisitor::onList(List *l)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::List)) {
        func()(l);
    }

    for (auto it = l->items().cbegin(), last = l->items().cend(); it != last; ++it) {
        if ((*it)->type() == ItemType::ListItem && inc.nextAllowed()) {
            onListItem(static_cast<ListItem *>(it->get()), true);
        }
    }
}

void AlgoVisitor::onTable(Table *t)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Table)) {
        func()(t);
    }

    if (!t->isEmpty() && inc.nextAllowed()) {
        int columns = 0;

        for (auto th = (*t->rows().cbegin())->cells().cbegin(), last = (*t->rows().cbegin())->cells().cend();
             th != last;
             ++th) {
            this->onTableCell(th->get());

            ++columns;
        }

        for (auto r = std::next(t->rows().cbegin()), rlast = t->rows().cend(); r != rlast; ++r) {
            int i = 0;

            for (auto c = (*r)->cells().cbegin(), clast = (*r)->cells().cend(); c != clast; ++c) {
                this->onTableCell(c->get());

                ++i;

                if (i == columns) {
                    break;
                }
            }
        }
    }
}

void AlgoVisitor::onAnchor(Anchor *a)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Anchor)) {
        func()(a);
    }
}

void AlgoVisitor::onRawHtml(RawHtml *h)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::RawHtml)) {
        func()(h);
    }
}

void AlgoVisitor::onHorizontalLine(HorizontalLine *l)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::HorizontalLine)) {
        func()(l);
    }
}

void AlgoVisitor::onLink(Link *l)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Link)) {
        func()(l);
    }

    if (inc.nextAllowed()) {
        if (!l->img()->isEmpty()) {
            onImage(l->img().get());
        } else if (l->p() && !l->p()->isEmpty()) {
            onParagraph(l->p().get(), false);
        }
    }
}

void AlgoVisitor::onImage(Image *i)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Image)) {
        func()(i);
    }
}

void AlgoVisitor::onFootnoteRef(FootnoteRef *ref)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::FootnoteRef)) {
        func()(ref);
    }
}

void AlgoVisitor::onListItem(ListItem *i,
                             bool,
                             bool skipOpeningWrap,
                             ListLooseness looseness)
{
    Q_UNUSED(skipOpeningWrap)
    Q_UNUSED(looseness)

    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::ListItem)) {
        func()(i);
    }

    if (inc.nextAllowed()) {
        Visitor::onListItem(i, true);
    }
}

void AlgoVisitor::onTableCell(TableCell *c)
{
    Visitor::onTableCell(c);
}

void AlgoVisitor::onFootnote(Footnote *f)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::Footnote)) {
        func()(f);
    }

    if (inc.nextAllowed()) {
        Visitor::onFootnote(f);
    }
}

void AlgoVisitor::onYamlHeader(YAMLHeader *h)
{
    IncrementNestingLevel inc(currentNestingLevel(), maxNestingLevel(), types());

    if (inc.allowed(ItemType::YamlHeader)) {
        func()(h);
    }
}

void AlgoVisitor::onFootnotes(QSharedPointer<Document> doc)
{
    for (const auto &f : doc->footnotesMap()) {
        this->onFootnote(f.footnote().get());
    }
}

//
// AlgoVisitor::IncrementNestingLevel
//

struct AlgoVisitor::IncrementNestingLevelPrivate {
    IncrementNestingLevelPrivate(unsigned int &l,
                                 const unsigned int &m,
                                 const QVector<ItemType> &t)
        : m_level(l)
        , m_maxNestingLevel(m)
        , m_types(t)
    {
    }

    /*
     * Reference to nesting level.
     */
    unsigned int &m_level;
    /*
     * Maximum allowed nesting level.
     */
    const unsigned int &m_maxNestingLevel;
    /*
     * Reference to list of allowed types.
     */
    const QVector<ItemType> &m_types;
};

AlgoVisitor::IncrementNestingLevel::IncrementNestingLevel(unsigned int &l,
                                                          const unsigned int &m,
                                                          const QVector<ItemType> &t)
    : m_d(new IncrementNestingLevelPrivate(l,
                                           m,
                                           t))
{
    ++m_d->m_level;
}

AlgoVisitor::IncrementNestingLevel::~IncrementNestingLevel()
{
    --m_d->m_level;
}

bool AlgoVisitor::IncrementNestingLevel::allowed(ItemType t) const
{
    return ((m_d->m_maxNestingLevel == 0 || m_d->m_level <= m_d->m_maxNestingLevel)
            && std::find(m_d->m_types.cbegin(), m_d->m_types.cend(), t) != m_d->m_types.cend());
}

bool AlgoVisitor::IncrementNestingLevel::nextAllowed() const
{
    return (m_d->m_maxNestingLevel == 0 || m_d->m_level + 1 <= m_d->m_maxNestingLevel);
}

} /* namespace details */

void forEach(const QVector<ItemType> &types,
             QSharedPointer<Document> doc,
             ItemFunctor func,
             unsigned int maxNestingLevel)
{
    details::AlgoVisitor v(maxNestingLevel, types, func);

    v.walk(doc);
}

} /* namespace MD */
