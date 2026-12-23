/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "underline_emphasis_parser.h"

namespace MD
{

class UnderlineEmphasisParserPrivate
{
public:
    static const QChar m_symbol;
};

const QChar UnderlineEmphasisParserPrivate::m_symbol = QLatin1Char('_');

UnderlineEmphasisParser::UnderlineEmphasisParser()
    : m_d(new UnderlineEmphasisParserPrivate)
{
}

UnderlineEmphasisParser::~UnderlineEmphasisParser() = default;

const QChar &UnderlineEmphasisParser::symbol() const
{
    return m_d->m_symbol;
}

inline bool isAlphaNumeric(const QChar &c)
{
    return (c.isLetterOrNumber() || c.isSurrogate() || c.isMark() || c.category() == QChar::Other_Format);
}

bool UnderlineEmphasisParser::isLeftFlanking(const QChar &before,
                                             const QChar &after) const
{
    return AsteriskEmphasisParser::isLeftFlanking(before, after) && !(isAlphaNumeric(before) && isAlphaNumeric(after));
}

bool UnderlineEmphasisParser::isRightFlanking(const QChar &before,
                                              const QChar &after) const
{
    return AsteriskEmphasisParser::isRightFlanking(before, after) && !(isAlphaNumeric(before) && isAlphaNumeric(after));
}

} /* namespace MD */
