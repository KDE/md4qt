/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "inline_context.h"

namespace MD
{

struct InlineContext::DelimiterPrivate {
    DelimiterPrivate() = default;
    DelimiterPrivate(qsizetype pos,
                     qsizetype line,
                     bool leftFlanking,
                     bool rightFlanking,
                     InlineParser *parser)
        : m_pos(pos)
        , m_line(line)
        , m_leftFlanking(leftFlanking)
        , m_rightFlanking(rightFlanking)
        , m_parser(parser)
    {
    }

    /*
     * Position.
     */
    qsizetype m_pos = -1;
    /*
     * Line number.
     */
    qsizetype m_line = -1;
    /*
     * Is left flanking?
     *      * \note Used in emphasises parsing only.
     */
    bool m_leftFlanking = false;
    /*
     * Is right flanking?
     *      * \note Used in emphasises parsing only.
     */
    bool m_rightFlanking = false;
    /*
     * Parser that produced this delimiter.
     */
    InlineParser *m_parser = nullptr;
};

InlineContext::Delimiter::Delimiter()
    : m_d(std::make_unique<DelimiterPrivate>())
{
}

InlineContext::Delimiter::~Delimiter()
{
}

InlineContext::Delimiter::Delimiter(qsizetype pos,
                                    qsizetype line,
                                    bool leftFlanking,
                                    bool rightFlanking,
                                    InlineParser *parser)
    : m_d(std::make_unique<DelimiterPrivate>(pos,
                                             line,
                                             leftFlanking,
                                             rightFlanking,
                                             parser))
{
}

InlineContext::Delimiter::Delimiter(const Delimiter &other)
    : m_d(std::make_unique<DelimiterPrivate>(*other.m_d))
{
}

InlineContext::Delimiter &InlineContext::Delimiter::operator=(const Delimiter &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<DelimiterPrivate>(*other.m_d);
        }
    }

    return *this;
}

InlineContext::Delimiter::Delimiter(Delimiter &&other) noexcept
    : m_d(std::move(other.m_d))
{
}

InlineContext::Delimiter &InlineContext::Delimiter::operator=(Delimiter &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
    }

    return *this;
}

qsizetype InlineContext::Delimiter::pos() const
{
    return m_d->m_pos;
}

qsizetype &InlineContext::Delimiter::pos()
{
    return m_d->m_pos;
}

qsizetype InlineContext::Delimiter::line() const
{
    return m_d->m_line;
}

qsizetype &InlineContext::Delimiter::line()
{
    return m_d->m_line;
}

bool InlineContext::Delimiter::leftFlanking() const
{
    return m_d->m_leftFlanking;
}

bool &InlineContext::Delimiter::leftFlanking()
{
    return m_d->m_leftFlanking;
}

bool InlineContext::Delimiter::rightFlanking() const
{
    return m_d->m_rightFlanking;
}

bool &InlineContext::Delimiter::rightFlanking()
{
    return m_d->m_rightFlanking;
}

InlineParser *InlineContext::Delimiter::parser() const
{
    return m_d->m_parser;
}

class InlineContextPrivate
{
public:
    InlineContext::DelimiterQueue m_delims;
    InlineContext::InlinesList m_inlines;
    ItemWithOpts::Styles m_openStyles;
    ItemWithOpts::Styles m_closeStyles;
};

InlineContext::InlineContext()
    : m_d(new InlineContextPrivate)
{
}

InlineContext::~InlineContext() = default;

InlineContext::DelimiterQueue &InlineContext::delims()
{
    return m_d->m_delims;
}

const InlineContext::DelimiterQueue &InlineContext::delims() const
{
    return m_d->m_delims;
}

ItemWithOpts::Styles &InlineContext::openStyles()
{
    return m_d->m_openStyles;
}

const ItemWithOpts::Styles &InlineContext::openStyles() const
{
    return m_d->m_openStyles;
}

ItemWithOpts::Styles &InlineContext::closeStyles()
{
    return m_d->m_closeStyles;
}

const ItemWithOpts::Styles &InlineContext::closeStyles() const
{
    return m_d->m_closeStyles;
}

InlineContext::InlinesList &InlineContext::inlines()
{
    return m_d->m_inlines;
}

const InlineContext::InlinesList &InlineContext::inlines() const
{
    return m_d->m_inlines;
}

} /* namespace MD */
