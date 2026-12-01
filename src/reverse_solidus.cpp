/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "reverse_solidus.h"
#include "constants.h"

namespace MD
{

class ReverseSolidusHandlerPrivate
{
public:
    bool m_now = false;
    bool m_reverseSolidus = false;
};

ReverseSolidusHandler::ReverseSolidusHandler()
    : m_d(new ReverseSolidusHandlerPrivate)
{
}

ReverseSolidusHandler::~ReverseSolidusHandler() = default;

bool ReverseSolidusHandler::process(const QChar &ch,
                                    bool additionalRule)
{
    if (ch == s_reverseSolidusChar && !isPrevReverseSolidus() && additionalRule) {
        m_d->m_reverseSolidus = true;
        m_d->m_now = true;

        return true;
    } else {
        return false;
    }
}

bool ReverseSolidusHandler::isPrevReverseSolidus() const
{
    return m_d->m_reverseSolidus && !m_d->m_now;
}

bool ReverseSolidusHandler::isNotEscaped(const QChar &ch,
                                         bool additionalRule)
{
    return (!process(ch, additionalRule) && !isPrevReverseSolidus());
}

bool ReverseSolidusHandler::isEscaped(const QChar &ch,
                                      bool additionalRule)
{
    return (!process(ch, additionalRule) && isPrevReverseSolidus());
}

void ReverseSolidusHandler::next()
{
    if (!m_d->m_now) {
        m_d->m_reverseSolidus = false;
    }

    m_d->m_now = false;
}

void ReverseSolidusHandler::clear()
{
    m_d->m_now = false;
    m_d->m_reverseSolidus = false;
}

} /* namespace MD */
