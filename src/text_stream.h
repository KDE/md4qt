/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

#ifndef MD4QT_MD_TEXT_STREAM_H_INCLUDED
#define MD4QT_MD_TEXT_STREAM_H_INCLUDED

// md4qt include.
#include "constants.h"
#include "md4qt_export.h"

// Qt include.
#include <QHash>
#include <QScopedPointer>
#include <QString>
#include <QStringView>
#include <QTextStream>

// C++ include.
#include <memory>
#include <utility>

/*!
 * \headerfile md4qt/text_stream.h
 * \inmodule md4qt
 * \title Text Streams
 * \brief Different text streams.
 */

namespace MD
{

class LinePrivate;

/*!
 * \class MD::Line
 * \inmodule md4qt
 * \inheaderfile md4qt/text_stream.h
 *
 * \brief Text line in the Markdown input document.
 *
 * Auxiliary string view like class to handle Markdown stuff. It handles tabulations and null
 * characters transparently for a developer. Current column in this class takes into account
 * a tabulation as needed.
 */
class MD4QT_EXPORT Line
{
public:
    Line();
    /*!
     * Constructor.
     *
     * \a v String view.
     *
     * \ ln Line number.
     */
    Line(QStringView v,
         qsizetype ln);
    ~Line();

    Line(const Line &other);
    Line &operator=(const Line &other);

    Line(Line &&other) noexcept;
    Line &operator=(Line &&other) noexcept;

    /*!
     * Returns column of the current character (taking into account variable length of tabulations).
     */
    qsizetype column() const;

    /*!
     * Returns position of the current charcter in the string (where tabulation is one character).
     */
    qsizetype position() const;

    /*!
     * Move current character to the end of string.
     */
    void skip();

    /*!
     * Returns length of the string.
     */
    qsizetype length() const;

    /*!
     * Returns line number.
     */
    qsizetype lineNumber() const;

    /*!
     * Returns previous character.
     */
    QChar prevChar() const;

    /*!
     * Return current character.
     */
    QChar currentChar() const;

    /*!
     * Returns next character.
     */
    QChar nextChar();

    /*!
     * Returns whether this string is empty.
     */
    bool isEmpty() const;

    struct StatePrivate;

    /*!
     * \class MD::Line::State
     * \inmodule md4qt
     * \inheaderfile md4qt/text_stream.h
     *
     * \brief Current state of the line.
     *
     * State of the line.
     */
    struct MD4QT_EXPORT State {
        State();
        State(qsizetype column,
              qsizetype pos);
        ~State();

        State(const State &other);
        State &operator=(const State &other);

        State(State &&other) noexcept;
        State &operator=(State &&other) noexcept;

        /*!
         * Returns column.
         */
        qsizetype column() const;
        /*!
         * Returns position.
         */
        qsizetype pos() const;

        /*!
         * Returns column.
         */
        qsizetype &column();
        /*!
         * Returns position.
         */
        qsizetype &pos();

    private:
        std::unique_ptr<StatePrivate> m_d;
    }; // struct State

    /*!
     * Save state.
     */
    void saveState();

    /*!
     * Restore state.
     *
     * \a state State.
     */
    void restoreState(const State *state = nullptr);

    /*!
     * Returns current state.
     */
    State currentState() const;

    /*!
     * Returns view.
     */
    const QStringView &view() const;

    /*!
     * Returns whether line at end.
     */
    bool atEnd() const;

    struct RollbackLinePrivate;

    /*!
     * \class MD::Line::RollbackLine
     * \inmodule md4qt
     * \inheaderfile md4qt/text_stream.h
     *
     * \brief Struct to make a rollback of line state on destruction.
     *
     * Auxiliary struct to make a rollback of line state on destruction. On construction state will be saved.
     */
    struct MD4QT_EXPORT RollbackLine {
        explicit RollbackLine(Line &line);
        ~RollbackLine();

        RollbackLine(const RollbackLine &other);
        RollbackLine &operator=(const RollbackLine &other);

        RollbackLine(RollbackLine &&other) noexcept;
        RollbackLine &operator=(RollbackLine &&other) noexcept;

        void enable(bool on = true);

    private:
        std::unique_ptr<RollbackLinePrivate> m_d;
    }; // struct RollbackLine

    /*!
     * Make a rollback point.
     */
    RollbackLine makeRollbackObject();

    /*!
     * Returns sliced copy of string.
     *
     * \a pos Start position
     *
     * \a len Length.
     */
    QString slicedCopy(qsizetype pos,
                       qsizetype len = -1) const;

    /*!
     * Returns sliced line.
     *
     * \a pos Start position
     *
     * \a len Length.
     */
    Line sliced(qsizetype pos,
                qsizetype len = -1);

private:
    QChar convert(const QChar &c) const;

private:
    std::unique_ptr<LinePrivate> m_d;
}; // class Line

class TextStreamBasePrivate;

/*!
 * \class MD::TextStreamBase
 * \inmodule md4qt
 * \inheaderfile md4qt/text_stream.h
 *
 * \brief Base class for text stream.
 *
 * This is common things for text streams used for splitting string into lines.
 */
class MD4QT_EXPORT TextStreamBase
{
protected:
    TextStreamBase();
    virtual ~TextStreamBase();

public:
    /*!
     * Returns whether stream at end.
     */
    virtual bool atEnd() const = 0;

    /*!
     * Returns current line from stream and moves to next line.
     */
    Line readLine();

    /*!
     * Returns current line from stream without any modifications of state.
     */
    Line currentLine();

    struct StatePrivate;

    /*!
     * \class MD::TextStreamBase::State
     * \inmodule md4qt
     * \inheaderfile md4qt/text_stream.h
     *
     * \brief Current state of the stream.
     *
     * State of the stream.
     */
    struct MD4QT_EXPORT State {
        State();
        ~State();

        State(const State &other);
        State &operator=(const State &other);

        State(State &&other) noexcept;
        State &operator=(State &&other) noexcept;

        /*!
         * Returns current position in stream.
         */
        qsizetype pos() const;
        /*!
         * Returns current line number.
         */
        qsizetype lineNumber() const;
        /*!
         * Returns last read symbol is a line ending.
         */
        bool lastLineEnding() const;

        /*!
         * Returns current position in stream.
         */
        qsizetype &pos();
        /*!
         * Returns current line number.
         */
        qsizetype &lineNumber();
        /*!
         * Returns last read symbol is a line ending.
         */
        bool &lastLineEnding();

    private:
        std::unique_ptr<StatePrivate> m_d;
    }; // struct state

    /*!
     * Save state (position) of stream to be able to restore it.
     */
    void saveState();

    /*!
     * Restore state.
     *
     * \a state State.
     */
    void restoreState(const State *state = nullptr);

    /*!
     * Returns current state.
     */
    State currentState() const;

    /*!
     * Moves stream position to the beginning of the given line number.
     *
     * Returns line with the given line number.
     *
     * \note This method does not take effect on not already read line.
     *
     * \a ln Line number.
     */
    Line moveTo(qsizetype ln);

protected:
    /*!
     * Returns current character from stream and moves to next character.
     */
    virtual QChar getChar() = 0;

    /*!
     * Returns data.
     */
    virtual const QChar *data() const = 0;

    /*!
     * Returns whether this stream is empty.
     */
    virtual bool isEmpty() const = 0;

    /*!
     * Returns length of the stream.
     */
    virtual qsizetype length() const = 0;

protected:
    /*!
     * Returns current state of the stream.
     */
    State &current();
    /*!
     * Saved state.
     */
    State &saved();
    /*!
     * Returns current state of the stream.
     */
    const State &current() const;
    /*!
     * Saved state.
     */
    const State &saved() const;

private:
    Q_DISABLE_COPY(TextStreamBase)

    QScopedPointer<TextStreamBasePrivate> m_d;
}; // class TextStreamBase

class TextStreamPrivate;

/*!
 * \class MD::TextStream
 * \inmodule md4qt
 * \inheaderfile md4qt/text_stream.h
 *
 * \brief Actual text stream.
 *
 * Text stream which task is to split string into lines. It handles "\n", "\r", "\r\n" correctly.
 */
class MD4QT_EXPORT TextStream final : public TextStreamBase
{
public:
    explicit TextStream(QTextStream &stream);
    ~TextStream() override;

    bool atEnd() const override;

protected:
    QChar getChar() override;
    const QChar *data() const override;
    bool isEmpty() const override;
    qsizetype length() const override;

private:
    Q_DISABLE_COPY(TextStream)

    QScopedPointer<TextStreamPrivate> m_d;
}; // class TextStream

class ParagraphStreamPrivate;

/*!
 * \class MD::ParagraphStream
 * \inmodule md4qt
 * \inheaderfile md4qt/text_stream.h
 *
 * \brief Text stream for paragraph processing.
 *
 * Text stream for paragraph processing.
 */
class MD4QT_EXPORT ParagraphStream final
{
public:
    /*!
     * \inmodule md4qt
     * \typealias MD::ParagraphStream::HashedLines
     * \relates md4qt/text_stream.h
     *
     * \brief Type of hashed lines.
     */
    using HashedLines = QHash<qsizetype, Line>;

    ParagraphStream(const HashedLines &lines,
                    qsizetype firstLineNumber,
                    qsizetype lastLineNumber);
    ~ParagraphStream();

    /*!
     * Returns next line.
     */
    Line readLine();

    /*!
     * Returns whether the stream at end.
     */
    bool atEnd() const;

    struct StatePrivate;

    /*!
     * \class MD::ParagraphStream::State
     * \inmodule md4qt
     * \inheaderfile md4qt/text_stream.h
     *
     * \brief Current state of the stream.
     *
     * State of the stream.
     */
    struct MD4QT_EXPORT State {
        State();
        ~State();

        State(const State &other);
        State &operator=(const State &other);

        State(State &&other) noexcept;
        State &operator=(State &&other) noexcept;

        /*!
         * Returns current line number.
         */
        qsizetype lineNumber() const;
        /*!
         * Returns current line number.
         */
        qsizetype &lineNumber();

        bool operator==(const State &other) const;
        bool operator!=(const State &other) const;

    private:
        std::unique_ptr<StatePrivate> m_d;
    }; // struct state

    /*!
     * Save state (position) of stream to be able to restore it.
     */
    void saveState();

    /*!
     * Restore state.
     *
     * \a state State.
     */
    void restoreState(const State *state = nullptr);

    /*!
     * Restore state before the given.
     *
     * \a st State.
     */
    void restoreStateBefore(const State &st);

    /*!
     * Returns current state.
     */
    State currentState() const;

private:
    Q_DISABLE_COPY(ParagraphStream)

    QScopedPointer<ParagraphStreamPrivate> m_d;
}; // class ParagraphStream

} /* namespace MD */

#endif // MD4QT_MD_TEXT_STREAM_H_INCLUDED
