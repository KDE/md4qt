/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "inline_parser.h"

namespace MD
{

class InlineParserPrivate
{
};

InlineParser::InlineParser()
    : m_d(new InlineParserPrivate)
{
}

InlineParser::~InlineParser() = default;

void InlineParser::pushState()
{
}

void InlineParser::popState()
{
}

} /* namespace MD */
