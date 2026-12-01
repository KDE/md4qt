/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "html.h"

namespace MD
{

namespace details
{

//
// HtmlVisitor
//

struct HtmlVisitor::FootnoteRefStuffPrivate {
    FootnoteRefStuffPrivate() = default;

    FootnoteRefStuffPrivate(QString id,
                            qsizetype count,
                            qsizetype current)
        : m_id(id)
        , m_count(count)
        , m_current(current)
    {
    }

    /*
     * ID of footnote.
     *
     * This ID places to {FOOTNOTE_ID}.
     */
    QString m_id;
    /*
     * Count of references with this ID.
     *
     * Used to generate back links from footnote to footnote reference.
     */
    qsizetype m_count = 0;
    /*
     * Number of footnote reference with this ID.
     *
     * This number places to {NUMBER_OF_REFERENCE_WITH_THIS_FOOTNOTE_ID}.
     */
    qsizetype m_current = 0;
};

HtmlVisitor::FootnoteRefStuff::FootnoteRefStuff()
    : m_d(std::make_unique<FootnoteRefStuffPrivate>())
{
}

HtmlVisitor::FootnoteRefStuff::FootnoteRefStuff(QString id,
                                                qsizetype count,
                                                qsizetype current)
    : m_d(std::make_unique<FootnoteRefStuffPrivate>(id,
                                                    count,
                                                    current))
{
}

HtmlVisitor::FootnoteRefStuff::~FootnoteRefStuff() = default;

HtmlVisitor::FootnoteRefStuff::FootnoteRefStuff(const FootnoteRefStuff &other)
    : m_d(std::make_unique<FootnoteRefStuffPrivate>(*other.m_d))
{
}

HtmlVisitor::FootnoteRefStuff &HtmlVisitor::FootnoteRefStuff::operator=(const FootnoteRefStuff &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<FootnoteRefStuffPrivate>(*other.m_d);
        }
    }

    return *this;
}

HtmlVisitor::FootnoteRefStuff::FootnoteRefStuff(FootnoteRefStuff &&other) noexcept
    : m_d(std::move(other.m_d))
{
}

HtmlVisitor::FootnoteRefStuff &HtmlVisitor::FootnoteRefStuff::operator=(FootnoteRefStuff &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
    }

    return *this;
}

QString &HtmlVisitor::FootnoteRefStuff::id()
{
    return m_d->m_id;
}

const QString &HtmlVisitor::FootnoteRefStuff::id() const
{
    return m_d->m_id;
}

qsizetype &HtmlVisitor::FootnoteRefStuff::count()
{
    return m_d->m_count;
}

qsizetype HtmlVisitor::FootnoteRefStuff::count() const
{
    return m_d->m_count;
}

qsizetype &HtmlVisitor::FootnoteRefStuff::current()
{
    return m_d->m_current;
}

qsizetype HtmlVisitor::FootnoteRefStuff::current() const
{
    return m_d->m_current;
}

class HtmlVisitorPrivate
{
public:
    /*
     * HTML content.
     */
    QString m_html;
    /*
     * Just collect footnote references?
     */
    bool m_justCollectFootnoteRefs = false;
    /*
     * Just process footnote references and don't increment count number.
     */
    bool m_dontIncrementFootnoteCount = false;
    /*
     * Is this HTML wrapped in artcile tag?
     */
    bool m_isWrappedInArticle = true;
    /*
     * Vector of processed footnotes references.
     */
    QVector<HtmlVisitor::FootnoteRefStuff> m_fns;
    /*
     * Map of IDs to set to corresponding items.
     */
    const IdsMap *m_idsMap = nullptr;
};

HtmlVisitor::HtmlVisitor()
    : m_d(new HtmlVisitorPrivate)
{
}

HtmlVisitor::~HtmlVisitor() = default;

QString &HtmlVisitor::html()
{
    return m_d->m_html;
}

bool &HtmlVisitor::justCollectFootnoteRefs()
{
    return m_d->m_justCollectFootnoteRefs;
}

bool &HtmlVisitor::dontIncrementFootnoteCount()
{
    return m_d->m_dontIncrementFootnoteCount;
}

bool &HtmlVisitor::isWrappedInArticle()
{
    return m_d->m_isWrappedInArticle;
}

QVector<HtmlVisitor::FootnoteRefStuff> &HtmlVisitor::fns()
{
    return m_d->m_fns;
}

const QVector<HtmlVisitor::FootnoteRefStuff> &HtmlVisitor::fns() const
{
    return m_d->m_fns;
}

const IdsMap *HtmlVisitor::idsMap() const
{
    return m_d->m_idsMap;
}

QString HtmlVisitor::toHtml(QSharedPointer<Document> doc,
                            const QString &footnoteBackLinkContent,
                            bool wrappedInArticle,
                            const IdsMap *idsMap)
{
    isWrappedInArticle() = wrappedInArticle;
    m_d->m_idsMap = idsMap;

    html().clear();
    fns().clear();

    this->process(doc);

    onFootnotes(footnoteBackLinkContent);

    return html();
}

QString HtmlVisitor::getId(Item *item) const
{
    if (item->type() != ItemType::Heading) {
        if (idsMap()) {
            const auto it = idsMap()->find(item);

            if (it != idsMap()->cend()) {
                return *it;
            }
        }
    } else {
        return static_cast<Heading *>(item)->label();
    }

    return {};
}

void HtmlVisitor::printId(Item *item)
{
    const auto id = getId(item);

    if (!id.isEmpty()) {
        html().push_back(QStringLiteral(" id=\""));
        html().push_back(id);
        html().push_back(QStringLiteral("\""));
    }
}

void HtmlVisitor::openStyle(const typename ItemWithOpts::Styles &styles)
{
    for (const auto &s : styles) {
        switch (s.style()) {
        case TextOption::BoldText:
            html().push_back(QStringLiteral("<strong>"));
            break;

        case TextOption::ItalicText:
            html().push_back(QStringLiteral("<em>"));
            break;

        case TextOption::StrikethroughText:
            html().push_back(QStringLiteral("<del>"));
            break;

        // LCOV_EXCL_START
        default:
            break;
            // LCOV_EXCL_STOP
        }
    }
}

void HtmlVisitor::closeStyle(const typename ItemWithOpts::Styles &styles)
{
    for (const auto &s : styles) {
        switch (s.style()) {
        case TextOption::BoldText:
            html().push_back(QStringLiteral("</strong>"));
            break;

        case TextOption::ItalicText:
            html().push_back(QStringLiteral("</em>"));
            break;

        case TextOption::StrikethroughText:
            html().push_back(QStringLiteral("</del>"));
            break;

        // LCOV_EXCL_START
        default:
            break;
            // LCOV_EXCL_STOP
        }
    }
}

void HtmlVisitor::onAddLineEnding()
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n"));
    }
}

void HtmlVisitor::onText(Text *t)
{
    if (!justCollectFootnoteRefs()) {
        openStyle(t->openStyles());

        html().push_back(prepareTextForHtml(t->text()));

        closeStyle(t->closeStyles());
    }
}

void HtmlVisitor::onMath(Math *m)
{
    if (!justCollectFootnoteRefs()) {
        openStyle(m->openStyles());

        html().push_back(m->isInline() ? QStringLiteral("$") : QStringLiteral("$$"));
        html().push_back(prepareTextForHtml(m->expr()));
        html().push_back(m->isInline() ? QStringLiteral("$") : QStringLiteral("$$"));

        closeStyle(m->closeStyles());
    }
}

void HtmlVisitor::onLineBreak(LineBreak *)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("<br />"));
    }
}

void HtmlVisitor::onParagraph(Paragraph *p,
                              bool wrap,
                              bool skipOpeningWrap)
{
    if (wrap && !justCollectFootnoteRefs() && !skipOpeningWrap) {
        html().push_back(QStringLiteral("<p dir=\"auto\""));
        printId(p);
        html().push_back(QStringLiteral(">"));
    }

    Visitor::onParagraph(p, wrap);

    if (wrap && !justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("</p>"));
    }
}

void HtmlVisitor::onHeading(Heading *h)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n"));
    }

    switch (h->level()) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        onHeading(h, QStringLiteral("h") + QString::number(h->level()));
        break;

    // LCOV_EXCL_START
    default:
        break;
        // LCOV_EXCL_STOP
    }

    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n"));
    }
}

void HtmlVisitor::onCode(Code *c)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n"));
        html().push_back(QStringLiteral("<pre"));
        printId(c);
        html().push_back(QStringLiteral("><code"));

        if (!c->syntax().isEmpty()) {
            html().push_back(QStringLiteral(" class=\"language-"));
            html().push_back(c->syntax());
            html().push_back(QStringLiteral("\""));
        }

        html().push_back(QStringLiteral(">"));
        html().push_back(prepareTextForHtml(c->text()));
        html().push_back(QStringLiteral("</code></pre>"));
        html().push_back(QStringLiteral("\n"));
    }
}

void HtmlVisitor::onInlineCode(Code *c)
{
    if (!justCollectFootnoteRefs()) {
        openStyle(c->openStyles());

        html().push_back(QStringLiteral("<code"));
        printId(c);
        html().push_back(QStringLiteral(">"));

        html().push_back(prepareTextForHtml(c->text()));

        html().push_back(QStringLiteral("</code>"));

        closeStyle(c->closeStyles());
    }
}

void HtmlVisitor::onBlockquote(Blockquote *b)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n<blockquote"));
        printId(b);
        html().push_back(QStringLiteral(">"));
    }

    Visitor::onBlockquote(b);

    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("</blockquote>\n"));
    }
}

void HtmlVisitor::onList(List *l)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n"));
    }

    typename ListItem::ListType type = ListItem::Ordered;
    bool first = true;

    for (auto it = l->items().cbegin(), last = l->items().cend(); it != last; ++it) {
        if ((*it)->type() == ItemType::ListItem) {
            auto *item = static_cast<ListItem *>(it->get());

            if (first) {
                type = item->listType();

                if (!justCollectFootnoteRefs()) {
                    if (type == ListItem::Ordered) {
                        html().push_back(QStringLiteral("<ol"));
                    } else {
                        html().push_back(QStringLiteral("<ul"));
                    }

                    printId(l);

                    if (item->isTaskList()) {
                        html().push_back(QStringLiteral(" class=\"contains-task-list\""));
                    }

                    html().push_back(QStringLiteral(" dir=\"auto\">\n"));
                }
            }

            onListItem(item, first, false, l->looseness());

            first = false;
        }
    }

    if (!first) {
        if (!justCollectFootnoteRefs()) {
            if (type == ListItem::Ordered) {
                html().push_back(QStringLiteral("</ol>\n"));
            } else {
                html().push_back(QStringLiteral("</ul>\n"));
            }
        }
    }
}

void HtmlVisitor::onTable(Table *t)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n"));
    }

    if (!t->isEmpty()) {
        if (!justCollectFootnoteRefs()) {
            html().push_back(QStringLiteral("<table"));
            printId(t);
            html().push_back(QStringLiteral("><thead><tr>\n"));
        }

        int columns = 0;

        for (auto th = (*t->rows().cbegin())->cells().cbegin(), last = (*t->rows().cbegin())->cells().cend();
             th != last;
             ++th) {
            if (!justCollectFootnoteRefs()) {
                html().push_back(QStringLiteral("<th"));
                html().push_back(tableAlignmentToHtml(t->columnAlignment(columns)));
                html().push_back(QStringLiteral(" dir=\"auto\">\n"));
            }

            this->onTableCell(th->get());

            if (!justCollectFootnoteRefs()) {
                html().push_back(QStringLiteral("\n</th>\n"));
            }

            ++columns;
        }

        if (!justCollectFootnoteRefs()) {
            html().push_back(QStringLiteral("</tr></thead><tbody>\n"));
        }

        for (auto r = std::next(t->rows().cbegin()), rlast = t->rows().cend(); r != rlast; ++r) {
            if (!justCollectFootnoteRefs()) {
                html().push_back(QStringLiteral("<tr>\n"));
            }

            int i = 0;

            for (auto c = (*r)->cells().cbegin(), clast = (*r)->cells().cend(); c != clast; ++c) {
                if (!justCollectFootnoteRefs()) {
                    html().push_back(QStringLiteral("\n<td"));
                    html().push_back(tableAlignmentToHtml(t->columnAlignment(i)));
                    html().push_back(QStringLiteral(" dir=\"auto\">\n"));
                }

                this->onTableCell(c->get());

                if (!justCollectFootnoteRefs()) {
                    html().push_back(QStringLiteral("\n</td>\n"));
                }

                ++i;

                if (i == columns) {
                    break;
                }
            }

            if (!justCollectFootnoteRefs()) {
                for (; i < columns; ++i) {
                    html().push_back(QStringLiteral("<td dir=\"auto\"></td>"));
                }

                html().push_back(QStringLiteral("\n</tr>\n"));
            }
        }

        if (!justCollectFootnoteRefs()) {
            html().push_back(QStringLiteral("</tbody></table>"));
        }
    }

    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("\n"));
    }
}

void HtmlVisitor::onAnchor(Anchor *a)
{
    if (!justCollectFootnoteRefs() && isWrappedInArticle()) {
        html().push_back(QStringLiteral("\n<div id=\""));
        html().push_back(a->label());
        html().push_back(QStringLiteral("\"></div>\n"));
    }
}

void HtmlVisitor::onRawHtml(RawHtml *h)
{
    if (!justCollectFootnoteRefs()) {
        openStyle(h->openStyles());

        html().push_back(h->text());

        closeStyle(h->closeStyles());
    }
}

void HtmlVisitor::onHorizontalLine(HorizontalLine *)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("<hr />"));
    }
}

void HtmlVisitor::onLink(Link *l)
{
    QString url = l->url();

    const auto lit = this->doc()->labeledLinks().find(url);

    if (lit != this->doc()->labeledLinks().cend()) {
        url = (*lit)->url();
    }

    if (std::find(this->anchors().cbegin(), this->anchors().cend(), url) != this->anchors().cend()) {
        url = QStringLiteral("#") + url;
    } else if (url.startsWith(QStringLiteral("#"))) {
        const auto it = this->doc()->labeledHeadings().find(url);

        if (it == this->doc()->labeledHeadings().cend()) {
            auto path = static_cast<Anchor *>(this->doc()->items().at(0).get())->label();
            const auto sp = path.lastIndexOf(QStringLiteral("/"));
            path.remove(sp, path.length() - sp);
            const auto p = url.indexOf(path) - 1;
            url.remove(p, url.length() - p);
        } else {
            url = (*it)->label();
        }
    }

    if (!justCollectFootnoteRefs()) {
        openStyle(l->openStyles());

        html().push_back(QStringLiteral("<a href=\""));
        html().push_back(url);
        html().push_back(QStringLiteral("\""));
        printId(l);
        html().push_back(QStringLiteral(">"));
    }

    if (l->p() && !l->p()->isEmpty()) {
        onParagraph(l->p().get(), false);
    } else if (!l->img()->isEmpty()) {
        if (!justCollectFootnoteRefs()) {
            onImage(l->img().get());
        }
    } else if (!l->text().isEmpty()) {
        if (!justCollectFootnoteRefs()) {
            html().push_back(prepareTextForHtml(l->text()));
        }
    } else {
        if (!justCollectFootnoteRefs()) {
            html().push_back(prepareTextForHtml(l->url()));
        }
    }

    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("</a>"));

        closeStyle(l->closeStyles());
    }
}

void HtmlVisitor::onImage(Image *i)
{
    if (!justCollectFootnoteRefs()) {
        openStyle(i->openStyles());

        html().push_back(QStringLiteral("<img src=\""));
        html().push_back(i->url());
        html().push_back(QStringLiteral("\" alt=\""));
        html().push_back(prepareTextForHtml(i->text()));
        html().push_back(QStringLiteral("\" style=\"max-width:100%;\""));
        printId(i);
        html().push_back(QStringLiteral(" />"));

        closeStyle(i->closeStyles());
    }
}

void HtmlVisitor::onFootnoteRef(FootnoteRef *ref)
{
    const auto fit = this->doc()->footnotesMap().find(ref->id());

    if (fit != this->doc()->footnotesMap().cend()) {
        const auto r = std::find_if(fns().begin(), fns().end(), [&ref](const auto &stuff) {
            return ref->id() == stuff.id();
        });

        if (!justCollectFootnoteRefs()) {
            openStyle(ref->openStyles());

            html().push_back(QStringLiteral("<sup>"));
            html().push_back(QStringLiteral("<a href=\"#"));
            html().push_back(ref->id());
            html().push_back(QStringLiteral("\" id=\"ref-"));
            html().push_back(ref->id());
            html().push_back(QStringLiteral("-"));
        }

        if (r == fns().end()) {
            if (!justCollectFootnoteRefs()) {
                html().push_back(QStringLiteral("1"));
            }
        } else {
            if (!justCollectFootnoteRefs()) {
                html().push_back(QString::number(++(r->current())));
            }

            if (!dontIncrementFootnoteCount()) {
                ++(r->count());
            }
        }

        if (!justCollectFootnoteRefs()) {
            html().push_back(QStringLiteral("\">"));
        }

        if (r == fns().end()) {
            if (!justCollectFootnoteRefs()) {
                html().push_back(QString::number(fns().size() + 1));
            }

            fns().push_back({ref->id(), 1, 1});
        } else if (!justCollectFootnoteRefs()) {
            html().push_back(QString::number(std::distance(fns().begin(), r) + 1));
        }

        if (!justCollectFootnoteRefs()) {
            html().push_back(QStringLiteral("</a></sup>"));

            closeStyle(ref->closeStyles());
        }
    } else {
        onText(static_cast<Text *>(ref));
    }
}

void HtmlVisitor::onListItem(ListItem *i,
                             bool first,
                             bool skipOpeningWrap,
                             ListLooseness looseness)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("<li"));
        printId(i);

        if (i->isTaskList()) {
            skipOpeningWrap = Visitor::wrapFirstParagraphInListItem(i, looseness);

            html().push_back(QStringLiteral(" class=\"task-list-item\">"));

            if (skipOpeningWrap && !i->isEmpty() && i->items().at(0)->type() == MD::ItemType::Paragraph) {
                html().push_back(QStringLiteral("<p dir=\"auto\">"));
            }

            html().push_back(
                QStringLiteral("<input "
                               "type=\"checkbox\" id=\"\" disabled=\"\" class=\"task-list-item-checkbox\""));

            if (i->isChecked()) {
                html().push_back(QStringLiteral(" checked=\"\""));
            }
        }

        if (i->listType() == ListItem::Ordered && first) {
            html().push_back(QStringLiteral(" value=\""));
            html().push_back(QString::number(i->startNumber()));
            html().push_back(QStringLiteral("\""));
        }

        html().push_back(QStringLiteral(">\n"));
    }

    Visitor::onListItem(i, first, skipOpeningWrap, looseness);

    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("</li>\n"));
    }
}

void HtmlVisitor::onHeading(Heading *h,
                            const QString &ht)
{
    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("<"));
        html().push_back(ht);
        html().push_back(headingIdToHtml(h));
        html().push_back(QStringLiteral(" dir=\"auto\">"));
    }

    if (h->text().get()) {
        onParagraph(h->text().get(), false);
    }

    if (!justCollectFootnoteRefs()) {
        html().push_back(QStringLiteral("</"));
        html().push_back(ht);
        html().push_back(QStringLiteral(">"));
    }
}

void HtmlVisitor::onFootnotes(const QString &footnoteBackLinkContent)
{
    if (!fns().empty()) {
        html().push_back(QStringLiteral("<section class=\"footnotes\"><ol dir=\"auto\">"));
    }

    int i = 1;

    // This copy is needed. First time we want to iterate on non-modified container.
    const auto tmpFns = fns();
    justCollectFootnoteRefs() = true;

    for (const auto &id : tmpFns) {
        const auto fit = this->doc()->footnotesMap().find(id.id());

        if (fit != this->doc()->footnotesMap().cend()) {
            this->onFootnote(fit->footnote().get());
        }
    }

    justCollectFootnoteRefs() = false;
    dontIncrementFootnoteCount() = true;

    for (const auto &id : std::as_const(fns())) {
        html().push_back(QStringLiteral("<li id=\""));
        html().push_back(id.id());
        html().push_back(QStringLiteral("\">"));
        ++i;

        const auto fit = this->doc()->footnotesMap().find(id.id());

        if (fit != this->doc()->footnotesMap().cend()) {
            this->onFootnote(fit->footnote().get());

            if (!footnoteBackLinkContent.isEmpty()) {
                QString backRef;
                qsizetype backRefPos = html().endsWith(QStringLiteral("</p>")) ? 4 : 0;

                for (qsizetype i = 1; i <= id.count(); ++i) {
                    backRef.push_back(QStringLiteral("<a href=\"#ref-"));
                    backRef.push_back(id.id());
                    backRef.push_back(QStringLiteral("-"));
                    backRef.push_back(QString::number(i));
                    backRef.push_back(QStringLiteral("\">"));
                    backRef.push_back(footnoteBackLinkContent);
                    backRef.push_back(QStringLiteral("</a>"));
                }

                html().insert(html().length() - backRefPos, backRef);
            }

            html().push_back(QStringLiteral("</li>"));
        }
    }

    if (!fns().empty()) {
        html().push_back(QStringLiteral("</ol></section>\n"));
    }
}

QString HtmlVisitor::headingIdToHtml(Heading *h)
{
    QString html;

    if (h->isLabeled()) {
        html.push_back(QStringLiteral(" id=\""));
        auto label = h->label();
        if (label.startsWith(QStringLiteral("#"))) {
            label.remove(0, 1);
        }
        html.push_back(label);
        html.push_back(QStringLiteral("\""));
    }

    return html;
}

QString HtmlVisitor::prepareTextForHtml(const QString &t)
{
    auto tmp = t;
    tmp.replace(QLatin1Char('&'), QStringLiteral("&amp;"));
    tmp.replace(QLatin1Char('<'), QStringLiteral("&lt;"));
    tmp.replace(QLatin1Char('>'), QStringLiteral("&gt;"));

    return tmp;
}

QString HtmlVisitor::tableAlignmentToHtml(typename Table::Alignment a)
{
    QString html;

    switch (a) {
    case Table::AlignLeft:
        html.push_back(QStringLiteral(" align=\"left\""));
        break;

    case Table::AlignCenter:
        html.push_back(QStringLiteral(" align=\"center\""));
        break;

    case Table::AlignRight:
        html.push_back(QStringLiteral(" align=\"right\""));
        break;

    // LCOV_EXCL_START
    default:
        break;
        // LCOV_EXCL_STOP
    }

    return html;
}

} /* namespace details */

} /* namespace MD */
