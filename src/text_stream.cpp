/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: MIT
*/

// md4qt include.
#include "text_stream.h"

namespace MD
{

//
// Line
//

class Line::StatePrivate
{
public:
    StatePrivate() = default;
    StatePrivate(qsizetype column,
                 qsizetype pos)
        : m_column(column)
        , m_pos(pos)
    {
    }

    /*
     * Column.
     */
    qsizetype m_column = 0;
    /*
     * Position.
     */
    qsizetype m_pos = 0;
};

Line::State::State()
    : m_d(new StatePrivate)
{
}

Line::State::State(qsizetype column,
                   qsizetype pos)
    : m_d(new StatePrivate(column,
                           pos))
{
}

Line::State::~State() = default;

Line::State::State(const State &other)
    : m_d(std::make_unique<StatePrivate>(*other.m_d))
{
}

Line::State &Line::State::operator=(const State &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<StatePrivate>(*other.m_d);
        }
    }

    return *this;
}

Line::State::State(State &&other) noexcept
    : m_d(std::move(other.m_d))
{
}

Line::State &Line::State::operator=(State &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
    }

    return *this;
}

qsizetype Line::State::column() const
{
    return m_d->m_column;
}

qsizetype Line::State::pos() const
{
    return m_d->m_pos;
}

qsizetype &Line::State::column()
{
    return m_d->m_column;
}

qsizetype &Line::State::pos()
{
    return m_d->m_pos;
}

struct Line::RollbackLinePrivate {
    RollbackLinePrivate(Line &line)
        : m_line(line)
        , m_state(m_line.currentState())
    {
    }

    RollbackLinePrivate(const RollbackLinePrivate &other)
        : m_line(other.m_line)
        , m_state(other.m_state)
        , m_enabled(other.m_enabled)
    {
    }

    RollbackLinePrivate &operator=(const RollbackLinePrivate &other)
    {
        if (this != &other) {
            m_line = other.m_line;
            m_state = other.m_state;
            m_enabled = other.m_enabled;
        }

        return *this;
    }

    RollbackLinePrivate(RollbackLinePrivate &&other) noexcept
        : m_line(other.m_line)
        , m_state(std::move(other.m_state))
        , m_enabled(std::move(other.m_enabled))
    {
    }

    RollbackLinePrivate &operator=(RollbackLinePrivate &&other) noexcept
    {
        if (this != &other) {
            m_line = other.m_line;
            m_state = std::move(other.m_state);
            m_enabled = std::move(other.m_enabled);
        }

        return *this;
    }

    Line &m_line;
    Line::State m_state;
    bool m_enabled = true;
};

Line::RollbackLine::RollbackLine(Line &line)
    : m_d(std::make_unique<RollbackLinePrivate>(line))
{
}

Line::RollbackLine::~RollbackLine()
{
    if (m_d->m_enabled) {
        m_d->m_line.restoreState(&m_d->m_state);
    }
}

Line::RollbackLine::RollbackLine(const RollbackLine &other)
    : m_d(std::make_unique<RollbackLinePrivate>(*other.m_d))
{
}

Line::RollbackLine &Line::RollbackLine::operator=(const RollbackLine &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<RollbackLinePrivate>(*other.m_d);
        }
    }

    return *this;
}

Line::RollbackLine::RollbackLine(RollbackLine &&other) noexcept
    : m_d(std::move(other.m_d))
{
}

Line::RollbackLine &Line::RollbackLine::operator=(RollbackLine &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
    }

    return *this;
}

void Line::RollbackLine::enable(bool on)
{
    m_d->m_enabled = on;
}

class LinePrivate
{
public:
    LinePrivate() = default;
    LinePrivate(QStringView v,
                qsizetype ln)
        : m_view(v)
        , m_lineNumber(ln)
    {
    }

    QStringView m_view;
    qsizetype m_lineNumber = -1;
    Line::State m_currentState;
    Line::State m_savedState;
};

Line::Line()
    : m_d(std::make_unique<LinePrivate>())
{
}

Line::Line(QStringView v,
           qsizetype ln)
    : m_d(std::make_unique<LinePrivate>(v,
                                        ln))
{
}

Line::~Line() = default;

Line::Line(const Line &other)
    : m_d(std::make_unique<LinePrivate>(*other.m_d))
{
}

Line &Line::operator=(const Line &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<LinePrivate>(*other.m_d);
        }
    }

    return *this;
}

Line::Line(Line &&other) noexcept
    : m_d(std::move(other.m_d))
{
}

Line &Line::operator=(Line &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
    }

    return *this;
}

qsizetype Line::column() const
{
    return m_d->m_currentState.column();
}

qsizetype Line::position() const
{
    return m_d->m_currentState.pos();
}

void Line::skip()
{
    m_d->m_currentState.pos() = length();
}

qsizetype Line::length() const
{
    return m_d->m_view.length();
}

qsizetype Line::lineNumber() const
{
    return m_d->m_lineNumber;
}

QChar Line::prevChar() const
{
    return (m_d->m_currentState.pos() > 0 ? convert(m_d->m_view[m_d->m_currentState.pos() - 1]) : QChar());
}

QChar Line::currentChar() const
{
    return (m_d->m_currentState.pos() < length() ? convert(m_d->m_view[m_d->m_currentState.pos()]) : QChar());
}

QChar Line::nextChar()
{
    if (m_d->m_currentState.pos() + 1 < length()) {
        if (m_d->m_view[m_d->m_currentState.pos()] == s_tabChar) {
            m_d->m_currentState.column() += s_tabSize - m_d->m_currentState.column() % s_tabSize;
        } else {
            ++m_d->m_currentState.column();
        }

        return convert(m_d->m_view[++m_d->m_currentState.pos()]);
    } else {
        if (m_d->m_currentState.pos() < length()) {
            m_d->m_currentState.pos() = length();
            ++m_d->m_currentState.column();
        }

        return {};
    }
}

bool Line::isEmpty() const
{
    return m_d->m_view.isEmpty();
}

void Line::saveState()
{
    m_d->m_savedState = m_d->m_currentState;
}

void Line::restoreState(const State *state)
{
    m_d->m_currentState = (state ? *state : m_d->m_savedState);
}

Line::State Line::currentState() const
{
    return m_d->m_currentState;
}

const QStringView &Line::view() const
{
    return m_d->m_view;
}

bool Line::atEnd() const
{
    return (position() == length());
}

Line::RollbackLine Line::makeRollbackObject()
{
    return RollbackLine(*this);
}

QString Line::slicedCopy(qsizetype pos,
                         qsizetype len) const
{
    if (len == -1) {
        len = length() - pos;
    }

    return QString(view().sliced(pos, len)).replace(QChar(), s_replaceChar);
}

Line Line::sliced(qsizetype pos,
                  qsizetype len)
{
    if (len == -1) {
        len = length() - pos;
    }

    return Line(view().sliced(pos, len), m_d->m_lineNumber);
}

QChar Line::convert(const QChar &c) const
{
    if (c.isNull()) {
        return s_replaceChar;
    } else if (c == s_tabChar) {
        return s_spaceChar;
    } else {
        return c;
    }
}

//
// TextStreamBase
//

struct TextStreamBase::StatePrivate {
    /*
     * Current position in stream.
     */
    qsizetype m_pos = 0;
    /*
     * Current line number.
     */
    qsizetype m_lineNumber = 0;
    /*
     * Last read symbol is a line ending.
     */
    bool m_lastLineEnding = false;
};

TextStreamBase::State::State()
    : m_d(std::make_unique<StatePrivate>())
{
}

TextStreamBase::State::~State() = default;

TextStreamBase::State::State(const State &other)
    : m_d(std::make_unique<StatePrivate>(*other.m_d))
{
}

TextStreamBase::State &TextStreamBase::State::operator=(const State &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<StatePrivate>(*other.m_d);
        }
    }

    return *this;
}

TextStreamBase::State::State(State &&other) noexcept
    : m_d(std::move(other.m_d))
{
}

TextStreamBase::State &TextStreamBase::State::operator=(State &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
    }

    return *this;
}

qsizetype TextStreamBase::State::pos() const
{
    return m_d->m_pos;
}

qsizetype TextStreamBase::State::lineNumber() const
{
    return m_d->m_lineNumber;
}

bool TextStreamBase::State::lastLineEnding() const
{
    return m_d->m_lastLineEnding;
}

qsizetype &TextStreamBase::State::pos()
{
    return m_d->m_pos;
}

qsizetype &TextStreamBase::State::lineNumber()
{
    return m_d->m_lineNumber;
}

bool &TextStreamBase::State::lastLineEnding()
{
    return m_d->m_lastLineEnding;
}

class TextStreamBasePrivate
{
public:
    /*
     * Current state of the stream.
     */
    TextStreamBase::State m_current;
    /*
     * Saved state.
     */
    TextStreamBase::State m_saved;
    QHash<qsizetype, std::pair<QStringView, TextStreamBase::State>> m_hashedLines;
};

TextStreamBase::TextStreamBase()
    : m_d(new TextStreamBasePrivate)
{
}

TextStreamBase::~TextStreamBase() = default;

TextStreamBase::State &TextStreamBase::current()
{
    return m_d->m_current;
}

TextStreamBase::State &TextStreamBase::saved()
{
    return m_d->m_saved;
}

const TextStreamBase::State &TextStreamBase::current() const
{
    return m_d->m_current;
}

const TextStreamBase::State &TextStreamBase::saved() const
{
    return m_d->m_saved;
}

Line TextStreamBase::currentLine()
{
    if (m_d->m_hashedLines.contains(current().lineNumber() - 1)) {
        auto line = m_d->m_hashedLines.value(current().lineNumber() - 1);

        return Line(line.first, line.second.lineNumber() - 1);
    } else {
        return {};
    }
}

Line TextStreamBase::readLine()
{
    if (m_d->m_hashedLines.contains(current().lineNumber())) {
        auto line = m_d->m_hashedLines.value(current().lineNumber());

        restoreState(&line.second);

        return Line(line.first, line.second.lineNumber() - 1);
    }

    auto makeLine = [this](QStringView view, const State &state) -> auto {
        this->m_d->m_hashedLines.insert(state.lineNumber() - 1, std::make_pair(view, state));

        return Line(view, state.lineNumber() - 1);
    };

    const auto start = current().pos();
    int endLength = 0;
    ++current().lineNumber();

    while (!atEnd()) {
        const auto c = getChar();

        if (c == s_newLineChar) {
            ++endLength;
            current().lastLineEnding() = true;
            return makeLine(QStringView(data() + start, current().pos() - start - endLength), current());
        } else if (c == s_carriageReturnChar) {
            ++endLength;
            current().lastLineEnding() = true;

            if (endLength > 1) {
                --current().pos();

                return makeLine(QStringView(data() + start, current().pos() - start - endLength + 1), current());
            }
        } else {
            current().lastLineEnding() = false;

            if (endLength) {
                --current().pos();

                return makeLine(QStringView(data() + start, current().pos() - start - endLength), current());
            }
        }
    }

    if (!isEmpty()) {
        if (start < length()) {
            return makeLine(QStringView(data() + start, current().pos() - start - endLength), current());
        } else {
            return makeLine(QStringView(), current());
        }
    } else {
        return Line(QStringView(), -1);
    }
}

void TextStreamBase::saveState()
{
    saved() = current();
}

void TextStreamBase::restoreState(const State *state)
{
    current() = (state ? *state : saved());
}

TextStreamBase::State TextStreamBase::currentState() const
{
    return current();
}

Line TextStreamBase::moveTo(qsizetype ln)
{
    if (m_d->m_hashedLines.contains(ln)) {
        auto line = m_d->m_hashedLines.value(ln);

        restoreState(&line.second);

        return Line(line.first, line.second.lineNumber() - 1);
    }

    return Line(QStringView(), -1);
}

//
// TextStream
//

class TextStreamPrivate
{
public:
    TextStreamPrivate(const QString &data)
        : m_data(data)
    {
    }

    QString m_data;
};

TextStream::TextStream(QTextStream &stream)
    : m_d(new TextStreamPrivate(stream.readAll()))
{
}

TextStream::~TextStream() = default;

bool TextStream::atEnd() const
{
    return (current().pos() >= m_d->m_data.length() + (current().lastLineEnding() ? 1 : 0));
}

QChar TextStream::getChar()
{
    if (current().pos() < m_d->m_data.length()) {
        return m_d->m_data[current().pos()++];
    } else {
        ++current().pos();
        return {};
    }
}

const QChar *TextStream::data() const
{
    return m_d->m_data.data();
}

bool TextStream::isEmpty() const
{
    return m_d->m_data.isEmpty();
}

qsizetype TextStream::length() const
{
    return m_d->m_data.length();
}

//
// ParagraphStream
//

struct ParagraphStream::StatePrivate {
    /*
     * Current line number.
     */
    qsizetype m_lineNumber = 0;
};

ParagraphStream::State::State()
    : m_d(std::make_unique<StatePrivate>())
{
}

ParagraphStream::State::~State() = default;

ParagraphStream::State::State(const State &other)
    : m_d(std::make_unique<StatePrivate>(*other.m_d))
{
}

ParagraphStream::State &ParagraphStream::State::operator=(const State &other)
{
    if (this != &other) {
        if (m_d) {
            *m_d = *other.m_d;
        } else {
            m_d = std::make_unique<StatePrivate>(*other.m_d);
        }
    }

    return *this;
}

ParagraphStream::State::State(State &&other) noexcept
    : m_d(std::move(other.m_d))
{
}

ParagraphStream::State &ParagraphStream::State::operator=(State &&other) noexcept
{
    if (this != &other) {
        m_d = std::move(other.m_d);
    }

    return *this;
}

qsizetype ParagraphStream::State::lineNumber() const
{
    return m_d->m_lineNumber;
}

qsizetype &ParagraphStream::State::lineNumber()
{
    return m_d->m_lineNumber;
}

bool ParagraphStream::State::operator==(const State &other) const
{
    return m_d->m_lineNumber == other.lineNumber();
}

bool ParagraphStream::State::operator!=(const State &other) const
{
    return !(operator==(other));
}

class ParagraphStreamPrivate
{
public:
    ParagraphStreamPrivate(const ParagraphStream::HashedLines &lines,
                           qsizetype lastLineNumber)
        : m_lines(lines)
        , m_lastLineNumber(lastLineNumber)
    {
    }

    ParagraphStream::HashedLines m_lines;
    ParagraphStream::State m_currentState;
    ParagraphStream::State m_savedState;
    qsizetype m_lastLineNumber;
};

ParagraphStream::ParagraphStream(const HashedLines &lines,
                                 qsizetype firstLineNumber,
                                 qsizetype lastLineNumber)
    : m_d(new ParagraphStreamPrivate(lines,
                                     lastLineNumber))
{
    State st;
    st.lineNumber() = firstLineNumber;

    restoreState(&st);
}

ParagraphStream::~ParagraphStream() = default;

Line ParagraphStream::readLine()
{
    return (!atEnd() ? m_d->m_lines.value(m_d->m_currentState.lineNumber()++) : Line());
}

bool ParagraphStream::atEnd() const
{
    return (m_d->m_currentState.lineNumber() > m_d->m_lastLineNumber);
}

void ParagraphStream::saveState()
{
    m_d->m_savedState = m_d->m_currentState;
}

void ParagraphStream::restoreState(const State *state)
{
    m_d->m_currentState = (state ? *state : m_d->m_savedState);
}

void ParagraphStream::restoreStateBefore(const State &st)
{
    m_d->m_currentState.lineNumber() = st.lineNumber() - 1;
}

ParagraphStream::State ParagraphStream::currentState() const
{
    return m_d->m_currentState;
}

} /* namespace MD */
