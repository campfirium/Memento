////////////////////////////////////////////////////////////////////////////////
//
// Copyright (c) 2024 Ripose
//
// This file is part of Memento.
//
// Memento is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, version 2 of the License.
//
// Memento is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with Memento.  If not, see <https://www.gnu.org/licenses/>.
//
////////////////////////////////////////////////////////////////////////////////

#include "englishquerygenerator.h"

#include <QVector>
#include <utility>

namespace
{
    [[nodiscard]]
    inline bool isWordChar(const QChar &ch)
    {
        return ch.isLetterOrNumber() || ch == '\'' || ch == '-' ||
            ch == QChar(0x2019); // Unicode apostrophe
    }
} // namespace

std::vector<SearchQuery> EnglishQueryGenerator::generateQueries(
    const QString &text) const
{
    std::vector<SearchQuery> queries;
    if (text.isEmpty() || !isWordChar(text.front()))
    {
        return queries;
    }

    QVector<int> wordBoundaries;
    int cursor = 0;
    while (cursor < text.size())
    {
        if (!isWordChar(text[cursor]))
        {
            break;
        }

        while (cursor < text.size() && isWordChar(text[cursor]))
        {
            ++cursor;
        }
        const int endOfWord = cursor;

        while (cursor < text.size() && text[cursor].isSpace())
        {
            ++cursor;
        }

        wordBoundaries.push_back(endOfWord);

        if (cursor >= text.size() || !isWordChar(text[cursor]))
        {
            break;
        }
    }

    for (int i = wordBoundaries.size() - 1; i >= 0; --i)
    {
        const int endPos = wordBoundaries[i];
        QString phrase = text.left(endPos);

        if (phrase.isEmpty())
        {
            continue;
        }

        SearchQuery query;
        query.source = SearchQuery::Source::exact;
        query.deconj = phrase;
        query.surface = phrase;
        queries.emplace_back(std::move(query));
    }

    return queries;
}
