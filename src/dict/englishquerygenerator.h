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

#ifndef ENGLISHQUERYGENERATOR_H
#define ENGLISHQUERYGENERATOR_H

#include "querygenerator.h"

/**
 * Generates search queries for English text by slicing phrases at word
 * boundaries instead of character boundaries.
 */
class EnglishQueryGenerator final : public QueryGenerator
{
public:
    virtual ~EnglishQueryGenerator() = default;

    /**
     * EnglishQueryGenerator is always valid.
     * @return Always returns true.
     */
    [[nodiscard]]
    inline bool valid() const override
    {
        return true;
    }

    /**
     * Generates queries by taking the leading phrase of the provided text and
     * trimming it back one word at a time. For example, the string
     * "take out the trash" would generate:
     * "take out the trash"
     * "take out the"
     * "take out"
     * "take"
     * @param text The text to turn into queries
     * @return The list of generated queries
     */
    [[nodiscard]]
    std::vector<SearchQuery> generateQueries(
        const QString &text) const override;
};

#endif // ENGLISHQUERYGENERATOR_H
