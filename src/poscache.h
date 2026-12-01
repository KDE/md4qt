/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

#ifndef MD4QT_MD_POSCACHE_H_INCLUDED
#define MD4QT_MD_POSCACHE_H_INCLUDED

// md4qt include.
#include "md4qt_export.h"
#include "visitor.h"

// Qt include.
#include <QScopedPointer>

/*!
 * \headerfile md4qt/poscache.h
 * \inmodule md4qt
 * \title Cache of Element's Positions
 * \brief Cache of element's positions and its utilities.
 */

namespace MD
{

class PosCachePrivate;

namespace details
{

struct PosRangePrivate;

//
// PosRange
//

/*!
 * \class MD::details::PosRange
 * \inmodule md4qt
 * \inheaderfile md4qt/poscache.h
 *
 * \brief Cached position of MD::Item.
 *
 * Just a data structure to hold information about positions and pointers to items.
 * Purely for internal use, a developer should not have a need to work with this structure.
 */
struct MD4QT_EXPORT PosRange {
    /*!
     * Initializing constructor.
     *
     * \a startColumn Start column.
     *
     * \a startLine Start line.
     *
     * \a endColumn End column.
     *
     * \a endLine End line.
     *
     * \a item This item.
     *
     * \a children Children items.
     */
    PosRange(qsizetype startColumn,
             qsizetype startLine,
             qsizetype endColumn,
             qsizetype endLine,
             Item *item = nullptr,
             const QVector<QSharedPointer<PosRange>> &children = {});

    /*!
     * Returns start column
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
     * Returns pointer to this item.
     */
    Item *item() const;
    /*!
     * Returns list of children.
     */
    const QVector<QSharedPointer<PosRange>> &children() const;
    /*!
     * Returns list of children.
     */
    QVector<QSharedPointer<PosRange>> &children();

    /*!
     * Returns whether position valid.
     */
    bool isValidPos() const;

private:
    Q_DISABLE_COPY(PosRange)

    QScopedPointer<PosRangePrivate> m_d;
};

// Look at this equality operator like on rectangles intersection.
// If rectangles in text intersect then rectangles are equal.
/*!
 * \relates MD::details::PosRange
 * \relates md4qt/poscache.h
 *
 * Returns whether both are equal.
 *
 * \a l Left operand.
 *
 * \a r Right operand.
 */
MD4QT_EXPORT bool operator==(const PosRange &l,
                             const PosRange &r);

/*!
 * \relates MD::details::PosRange
 * \relates md4qt/poscache.h
 *
 * Returns whether left is less of right.
 *
 * \a l Left operand.
 *
 * \a r Right operand.
 */
MD4QT_EXPORT bool operator<(const PosRange &l,
                            const PosRange &r);

}

//
// PosCache
//

/*!
 * \class MD::PosCache
 * \inmodule md4qt
 * \inheaderfile md4qt/poscache.h
 *
 * \brief Cache of Markdown items to be accessed via position.
 *
 * A visitor that during walking through a document gathers information about positions of items
 * and stores it internally. When positions cache is initialized a developer can search for items
 * by its positions with MD::PosCache::findFirstInCache method.
 *
 * A complexity of walking is O(N), whereas searching is LOG(N).
 *
 * \sa MD::Visitor
 */
class MD4QT_EXPORT PosCache : public MD::Visitor
{
public:
    /*!
     * Default constructor.
     */
    PosCache();
    ~PosCache() override;

    /*!
     * Initialize m_cache with the given document.
     *
     * \note Document should not be recursive.
     *
     * \a doc Document.
     */
    virtual void initialize(QSharedPointer<MD::Document> doc);

    /*!
     * \class MD::PosCache::Items
     * \inmodule md4qt
     *
     * \brief Vector of items.
     *
     * Vector with items, where front is a top-level item,
     * and back is most nested child.
     */
    using Items = QVector<Item *>;

    /*!
     * Returns first occurence of Markdown item with all first children by the given position.
     *
     * \a pos Position.
     */
    Items findFirstInCache(const MD::WithPosition &pos) const;

protected:
    /*!
     * Find in cache an item with the given position.
     *
     * \a vec Cache of position.
     *
     * \a pos Position of sought-for item.
     *
     * \a ordered Indicates that we sure that searching item places after everything.
     */
    details::PosRange *findInCache(const QVector<QSharedPointer<details::PosRange>> &vec,
                                   const details::PosRange &pos,
                                   bool ordered = false) const;

    /*!
     * Find in cache items with the given position with all parents.
     *
     * \a vec Cache.
     *
     * \a pos Position of sought-for item.
     *
     * \a res Reference to result of search.
     */
    void findFirstInCache(const QVector<QSharedPointer<details::PosRange>> &vec,
                          const details::PosRange &pos,
                          Items &res) const;

    /*!
     * Insert in cache.
     *
     * \a item Position for insertion.
     *
     * \a sort Should we sord when insert top-level item, or we can be sure that this item is last?
     *
     * \a insertInStack Indicates that this item is some kind a block with children that should be
     *                  added into stack for fast finding parent item for the next children. This
     *                  techinque allows to have O(N) walking complexity.
     */
    void insertInCache(const details::PosRange &item,
                       bool sort = false,
                       bool insertInStack = false);

protected:
    /*!
     * Cache user defined item.
     *
     * \a i Item.
     */
    void onUserDefined(Item *i) override;

    /*!
     * Cache shortcut link.
     *
     * \a l Link.
     */
    virtual void onReferenceLink(Link *l);

    void onAddLineEnding() override;

    /*!
     * Cache text item.
     *
     * \a t Text.
     */
    void onText(Text *t) override;

    /*!
     * Cache LaTeX math expression.
     *
     * \a m Math.
     */
    void onMath(Math *m) override;

    void onLineBreak(LineBreak *) override;

    /*!
     * Cache paragraph.
     *
     * \a p Paragraph.
     *
     * \a wrap Wrap this paragraph with something or no? It's useful to not wrap standalone
     *         paragraph in list item, for example.
     *
     * \a skipOpeningWrap Indicates that opening wrap should be added or no.
     */
    void onParagraph(Paragraph *p,
                     bool wrap,
                     bool skipOpeningWrap = false) override;

    /*!
     * Cache heading.
     *
     * \a h Heading.
     */
    void onHeading(Heading *h) override;

    /*!
     * Cache code.
     *
     * \a c Code.
     */
    void onCode(Code *c) override;

    /*!
     * Cache inline code.
     *
     * \a c Code.
     */
    void onInlineCode(Code *c) override;

    /*!
     * Cache blockquote.
     *
     * \a b Blockquote.
     */
    void onBlockquote(Blockquote *b) override;

    /*!
     * Cache list.
     *
     * \a l List.
     */
    void onList(List *l) override;

    /*!
     * Cache table.
     *
     * \a t Table.
     */
    void onTable(Table *t) override;

    void onAnchor(Anchor *) override;

    /*!
     * Cache raw HTML.
     *
     * \a h Raw HTML.
     */
    void onRawHtml(RawHtml *h) override;

    /*!
     * Cache horizontal line.
     *
     * \a l Horizontal line.
     */
    void onHorizontalLine(HorizontalLine *l) override;

    /*!
     * Cache link.
     *
     * \a l Link.
     */
    void onLink(Link *l) override;

    /*!
     * Cache image.
     *
     * \a i Image.
     */
    void onImage(Image *i) override;

    /*!
     * Cache footnote reference.
     *
     * \a ref Footnote reference.
     */
    void onFootnoteRef(FootnoteRef *ref) override;

    /*!
     * Cache footnote.
     *
     * \a f Footnote.
     */
    void onFootnote(Footnote *f) override;

    /*!
     * Handle YAML header.
     *
     * \a h YAML header.
     */
    void onYamlHeader(YAMLHeader *h) override;

    /*!
     * Cache list item.
     *
     * \a l List item.
     *
     * \a first Is this item first in the list?
     *
     * \a skipOpeningWrap Indicates that opening wrap should be added or no.
     *
     * \a looseness List looseness.
     */
    void onListItem(ListItem *l,
                    bool first,
                    bool skipOpeningWrap = false,
                    ListLooseness looseness = ListLooseness::Unknown) override;

protected:
    /*!
     * Returns cache.
     */
    QVector<QSharedPointer<details::PosRange>> &cache();
    /*!
     * Returns cache.
     */
    const QVector<QSharedPointer<details::PosRange>> &cache() const;
    /*!
     * Skip adding in cache.
     */
    bool &skipInCache();
    /*!
     * Skip adding in cache.
     */
    bool skipInCache() const;

private:
    Q_DISABLE_COPY(PosCache)

    QScopedPointer<PosCachePrivate> m_d;
}; // class PosCache

} /* namespace MD */

#endif // MD4QT_MD_POSCACHE_H_INCLUDED
