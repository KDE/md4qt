/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

#ifndef MD4QT_MD_INLINE_CONTEXT_H_INCLUDED
#define MD4QT_MD_INLINE_CONTEXT_H_INCLUDED

// md4qt include.
#include "doc.h"
#include "md4qt_export.h"

// Qt include.
#include <QQueue>
#include <QScopedPointer>

// C++ include.
#include <memory>

/*!
 * \headerfile md4qt/inline_context.h
 * \inmodule md4qt
 * \title Inline Context Utilities
 * \brief Inline context utilities.
 */

namespace MD
{

class InlineParser;
class InlineContextPrivate;

/*!
 * \class MD::InlineContext
 * \inmodule md4qt
 * \inheaderfile md4qt/inline_context.h
 *
 * \brief Inline parsing context.
 *
 * Auxiliary class for inlines parsing process.
 */
class MD4QT_EXPORT InlineContext final
{
public:
    InlineContext();
    ~InlineContext();

    struct DelimiterPrivate;

    /*!
     * \class MD::InlineContext::Delimiter
     * \inmodule md4qt
     * \inheaderfile md4qt/inline_context.h
     *
     * \brief Delimiter description.
     *
     * Delimiter description.
     */
    struct MD4QT_EXPORT Delimiter {
        Delimiter();
        ~Delimiter();

        Delimiter(qsizetype pos,
                  qsizetype line,
                  bool leftFlanking,
                  bool rightFlanking,
                  InlineParser *parser);

        Delimiter(const Delimiter &other);
        Delimiter &operator=(const Delimiter &other);

        Delimiter(Delimiter &&other) noexcept;
        Delimiter &operator=(Delimiter &&other) noexcept;

        /*!
         * Returns position.
         */
        qsizetype pos() const;
        /*!
         * Returns position.
         */
        qsizetype &pos();
        /*!
         * Returns line number.
         */
        qsizetype line() const;
        /*!
         * Returns line number.
         */
        qsizetype &line();
        /*!
         * Returns is left flanking?
         */
        bool leftFlanking() const;
        /*!
         * Returns is left flanking?
         */
        bool &leftFlanking();
        /*!
         * Returns is right flanking?
         */
        bool rightFlanking() const;
        /*!
         * Returns is right flanking?
         */
        bool &rightFlanking();
        /*!
         * Returns parser that produced this delimiter.
         */
        InlineParser *parser() const;

    private:
        std::unique_ptr<DelimiterPrivate> m_d;
    }; // struct Emphasis

    /*!
     * \typealias MD::InlineContext::DelimiterQueue
     * \inmodule md4qt
     * \relates md4qt/inline_context.h
     *
     * \brief Type of queue of delimiters.
     */
    using DelimiterQueue = QQueue<Delimiter>;

    /*!
     * Returns delimiters queue.
     */
    DelimiterQueue &delims();
    /*!
     * Returns delimiters queue.
     */
    const DelimiterQueue &delims() const;

    /*!
     * Returns parsed all opening styles.
     */
    ItemWithOpts::Styles &openStyles();
    /*!
     * Returns parsed all opening styles.
     */
    const ItemWithOpts::Styles &openStyles() const;

    /*!
     * Returns parsed all closing styles.
     */
    ItemWithOpts::Styles &closeStyles();
    /*!
     * Returns parsed all closing styles.
     */
    const ItemWithOpts::Styles &closeStyles() const;

    /*!
     * \typealias MD::InlineContext::InlinesList
     * \inmodule md4qt
     * \relates md4qt/inline_context.h
     *
     * \brief Type of list of parsed inlines.
     */
    using InlinesList = QVector<QSharedPointer<ItemWithOpts>>;

    /*!
     * Returns list of parsed inlines.
     */
    InlinesList &inlines();
    /*!
     * Returns list of parsed inlines.
     */
    const InlinesList &inlines() const;

private:
    Q_DISABLE_COPY(InlineContext)

    QScopedPointer<InlineContextPrivate> m_d;
}; // class InlineContext

} /* namespace MD */

#endif // MD4QT_MD_INLINE_CONTEXT_H_INCLUDED
