/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

#ifndef MD4QT_MD_UTILS_H_INCLUDED
#define MD4QT_MD_UTILS_H_INCLUDED

// md4qt include.
#include "doc.h"
#include "md4qt_export.h"
#include "text_stream.h"

/*!
 * \headerfile md4qt/utils.h
 * \inmodule md4qt
 * \title Utility Functions
 * \brief Helper functions for md4qt.
 */

namespace MD
{

class Context;
class StyleDelim;

/*!
 * \relates md4qt/utils.h
 *
 * Get Markdown string from paragraph stream.
 *
 * \a stream Stream.
 *
 * \a startPos Start position.
 *
 * \a startLine Start line.
 *
 * \a endPos End position.
 *
 * \a endLine End line.
 */
MD4QT_EXPORT QString getMarkdownContent(ParagraphStream &stream,
                                        qsizetype startPos,
                                        qsizetype startLine,
                                        qsizetype endPos,
                                        qsizetype endLine);

/*!
 * \relates md4qt/utils.h
 *
 * Skip characters by the given predicate.
 *
 * \a line String.
 *
 * \a pred Predicate.
 */
template<class Pred>
inline void skipIf(Line &line,
                   Pred pred)
{
    while (line.position() < line.length() && pred(line.currentChar())) {
        line.nextChar();
    }
}

/*!
 * \relates md4qt/utils.h
 *
 * Returns first position of character not satisfying to predicate.
 *
 * \a startPos Start position.
 *
 * \a line String.
 *
 * \a pred Predicate.
 *
 * \a endPos End position. -1 means last character in the string.
 *
 * \sa MD::skipIfBackward
 */
template<class Pred>
inline qsizetype skipIf(qsizetype startPos,
                        const QString &line,
                        Pred pred,
                        qsizetype endPos = -1)
{
    endPos = (endPos < line.length() && endPos > -1 ? endPos : line.length());

    while (startPos < endPos && pred(line[startPos])) {
        ++startPos;
    }

    return startPos;
}

/*!
 * \relates md4qt/utils.h
 *
 * Returns first position of character not satisfying to predicate moving in backward order.
 *
 * \a startPos Start position.
 *
 * \a line String.
 *
 * \a pred Predicate.
 *
 * \a endPos End position. -1 means first character in the string. End position is inclusive.
 *
 * \sa MD::skipIf
 */
template<class Pred>
inline qsizetype skipIfBackward(qsizetype startPos,
                                const QString &line,
                                Pred pred,
                                qsizetype endPos = -1)
{
    const auto lastPos = line.length() - 1;

    if (startPos > lastPos) {
        startPos = lastPos;
    }

    if (startPos < 0) {
        return -1;
    }

    endPos = (endPos >= 0 && endPos <= lastPos && endPos <= startPos ? endPos : 0);

    while (startPos >= endPos && pred(line[startPos])) {
        --startPos;
    }

    return startPos;
}

/*!
 * \relates md4qt/utils.h
 *
 * Skip space characters.
 *
 * \a line String.
 */
MD4QT_EXPORT void skipSpaces(Line &line);

/*!
 * \relates md4qt/utils.h
 *
 * Return whether the given line is empty starting at the current position.
 *
 * \a line Line.
 */
MD4QT_EXPORT bool isEmptyLine(Line &line);

/*!
 * \relates md4qt/utils.h
 *
 * Read link's destination.
 *
 * \a line Line
 */
MD4QT_EXPORT QString readLinkDestination(Line &line);

/*!
 * \relates md4qt/utils.h
 *
 * Remove backslashes from string.
 *
 * \a str String.
 */
MD4QT_EXPORT void removeBackslashes(QString &str);

/*!
 * \relates md4qt/utils.h
 *
 * Replace entities in the string with corresponding character.
 *
 * \a str String for modifications.
 */
MD4QT_EXPORT void replaceEntity(QString &str);

/*!
 * \relates md4qt/utils.h
 *
 * Read link's title.
 *
 * \a line Line.
 *
 * \a startChar Receiver for surrounding of title character.
 *
 * \a startParenthesisCount Receiver for count of start parenthesis.
 *
 * \a startPos Receiver for a start position.
 *
 * \a endStarted Receiver for flag means that title is ended.
 */
MD4QT_EXPORT QString readLinkTitle(Line &line,
                                   QChar &startChar,
                                   int &startParenthesisCount,
                                   qsizetype &startPos,
                                   bool &endStarted);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether string a horizontal line?
 *
 * \a s String for checking.
 */
MD4QT_EXPORT bool isHorizontalLine(Line &s);

/*!
 * \relates md4qt/utils.h
 *
 * Skip escaped sequence of characters till first space.
 *
 * \a line String for reading.
 *
 * \a endPos Receiver of last character's position in sequence.
 */
MD4QT_EXPORT QString readEscapedSequence(Line &line,
                                         qsizetype *endPos = nullptr);

/*!
 * \relates md4qt/utils.h
 *
 * Returns compare state of two style delimiters by theirs positions.
 *
 * \a s1 Left operand.
 *
 * \a s2 Right operand.
 */
MD4QT_EXPORT bool operator<(const StyleDelim &s1,
                            const StyleDelim &s2);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the give object is in the given place.
 *
 * \a where Place where to check if object is in.
 *
 * \a what Object to check.
 */
MD4QT_EXPORT bool isIn(const WithPosition &where,
                       const WithPosition &what);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the give symbol is ASCII control character.
 *
 * \a ch Symbol.
 */
MD4QT_EXPORT bool isAsciiControl(const QChar &ch);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the given string a valid URL?
 *
 * \a url String for checking.
 */
MD4QT_EXPORT bool isValidUrl(const QString &url);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the given string is an absolute URI according to CommonMark's
 * autolink grammar.
 *
 * \a uri String for checking.
 */
MD4QT_EXPORT bool isCommonMarkAutolinkUri(const QString &uri);

/*
    "^[a-zA-Z0-9.!#$%&'*+/=?^_`{|}~-]+@[a-zA-Z0-9](?:[a-zA-Z0-9-]{0,61}[a-zA-Z0-9])?"
    "(?:\\.[a-zA-Z0-9](?:[a-zA-Z0-9-]{0,61}[a-zA-Z0-9])?)*$"
*/
/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the given string a valid email?
 *
 * \a url String for checking.
 */
MD4QT_EXPORT bool isEmail(const QString &url);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the given character is an ASCII letter.
 *
 * \a c Character.
 */
MD4QT_EXPORT bool isAsciiLetter(const QChar &c);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the given string a valid HTML tag.
 *
 * \a tag String for checking.
 */
MD4QT_EXPORT bool isValidTagName(const QString &tag);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the HTML attribute name was read.
 *
 * \a line Line.
 */
MD4QT_EXPORT bool readHtmlAttrName(Line &line);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the HTML attribute value was read.
 *
 * \a line Line.
 */
MD4QT_EXPORT bool readHtmlAttrValue(Line &line);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the HTML attributes was read.
 *
 * \a line Line.
 */
MD4QT_EXPORT bool readHtmlAttributes(Line &line);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the HTML tag was read.
 *
 * \a tag HTML tag name.
 *
 * \a line Line.
 *
 * \a closed Flags whether closing ">" was presented.
 */
MD4QT_EXPORT bool isHtmlTag(const QString &tag,
                            Line &line,
                            bool closed);

/*!
 * \relates md4qt/utils.h
 *
 * Returns HTML tag rule.
 *
 * \a line Line.
 */
MD4QT_EXPORT int htmlTagRule(Line &line);

/*!
 * \relates md4qt/utils.h
 *
 * Returns whether the HTML tag was closed.
 *
 * \a line Line.
 *
 * \a rule HTML tag rule.
 *
 * \a onSameLine Flags that check is going on the same line as opening "<" character.
 */
MD4QT_EXPORT bool isClosed(Line &line,
                           int rule,
                           bool onSameLine);

/*!
 * \relates md4qt/utils.h
 *
 * Returns indent from column.
 *
 * \a c Column.
 */
MD4QT_EXPORT qsizetype indentFromColumn(int c);

} /* namespace MD */

#endif // MD4QT_MD_UTILS_H_INCLUDED
