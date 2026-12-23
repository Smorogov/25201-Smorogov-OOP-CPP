#pragma once

#include <cstddef>
#include <istream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

template <typename... Types>
class CSVParser {
public:
    typedef std::tuple<Types...> value_type;

    class Iterator {
    public:
        typedef std::input_iterator_tag iterator_category;
        typedef std::tuple<Types...> value_type;
        typedef std::ptrdiff_t difference_type;
        typedef const value_type* pointer;
        typedef const value_type& reference;

        Iterator()
            : parser_(NULL), position_(0), current_() {
        }

        reference operator*() const {
            return current_;
        }

        pointer operator->() const {
            return &current_;
        }

        Iterator& operator++() {
            if (parser_ != NULL)
                parser_->readNext(*this);

            return *this;
        }

        Iterator operator++(int) {
            Iterator previous(*this);
            ++(*this);
            return previous;
        }

        friend bool operator==(const Iterator& left, const Iterator& right) {
            if (left.parser_ == NULL && right.parser_ == NULL)
                return true;

            return left.parser_ == right.parser_
                && left.position_ == right.position_;
        }

        friend bool operator!=(const Iterator& left, const Iterator& right) {
            return !(left == right);
        }

    private:
        friend class CSVParser;

        explicit Iterator(CSVParser* parser)
            : parser_(parser), position_(0), current_() {
        }

        CSVParser* parser_;
        std::size_t position_;
        value_type current_;
    };

    explicit CSVParser(
        std::istream& input,
        std::size_t skip_lines = 0,
        char row_delimiter = '\n',
        char column_delimiter = ',',
        char quote_character = '"')
        : input_(input),
          row_delimiter_(row_delimiter),
          column_delimiter_(column_delimiter),
          quote_character_(quote_character),
          current_line_(1),
          position_counter_(0) {
        if (row_delimiter_ == column_delimiter_
            || row_delimiter_ == quote_character_
            || column_delimiter_ == quote_character_) {
            throw std::invalid_argument(
                "CSV delimiters and quote character must be different");
        }

        skipLines(skip_lines);
    }

    Iterator begin() {
        Iterator iterator(this);
        readNext(iterator);
        return iterator;
    }

    Iterator end() const {
        return Iterator();
    }

private:
    std::istream& input_;
    char row_delimiter_;
    char column_delimiter_;
    char quote_character_;
    std::size_t current_line_;
    std::size_t position_counter_;
    
    void skipLines(std::size_t count) {
        for (std::size_t i = 0; i < count; ++i) {
            char character;
            bool line_finished = false;

            while (input_.get(character)) {
                if (character == row_delimiter_) {
                    ++current_line_;
                    line_finished = true;
                    break;
                }
            }

            if (!line_finished)
                break;
        }
    }

    static std::runtime_error makeError(
        std::size_t line,
        std::size_t column,
        const std::string& message) {
        return std::runtime_error(
            "CSV parse error at line " + std::to_string(line)
            + ", column " + std::to_string(column)
            + ": " + message);
    }

    bool readRecord(std::vector<std::string>& fields) {
        std::string field;
        bool in_quotes = false;
        bool after_quote = false;
        bool record_started = false;

        while (true) {
            char character;

            if (!input_.get(character)) {
                if (in_quotes) {
                    throw makeError(
                        current_line_, fields.size() + 1,
                        "unterminated quoted field");
                }

                if (!record_started)
                    return false;

                fields.push_back(field);
                return true;
            }

            record_started = true;

            if (in_quotes) {
                if (character == quote_character_) {
                    if (input_.peek() == quote_character_) {
                        input_.get(character);
                        field += quote_character_;
                    }
                    else {
                        in_quotes = false;
                        after_quote = true;
                    }
                }
                else {
                    if (character == row_delimiter_)
                        ++current_line_;

                    field += character;
                }

                continue;
            }

            if (after_quote) {
                if (character == column_delimiter_) {
                    fields.push_back(field);
                    field.clear();
                    after_quote = false;
                    continue;
                }

                if (character == row_delimiter_) {
                    fields.push_back(field);
                    ++current_line_;
                    return true;
                }


                if (character == '\r' && row_delimiter_ == '\n'
                    && input_.peek() == '\n') {
                    input_.get(character);
                    fields.push_back(field);
                    ++current_line_;
                    return true;
                }

                throw makeError(
                    current_line_, fields.size() + 1,
                    "unexpected character after closing quote");
            }

            if (character == quote_character_) {
                if (field.empty()) {
                    in_quotes = true;
                    continue;
                }

                throw makeError(
                    current_line_, fields.size() + 1,
                    "quote inside unquoted field");
            }

            if (character == column_delimiter_) {
                fields.push_back(field);
                field.clear();
                continue;
            }

            if (character == row_delimiter_) {
                fields.push_back(field);
                ++current_line_;
                return true;
            }

            if (character == '\r' && row_delimiter_ == '\n'
                && input_.peek() == '\n') {
                input_.get(character);
                fields.push_back(field);
                ++current_line_;
                return true;
            }

            field += character;
        }
    }


    // Для строк преобразование не требуется.
    static void convertValue(
        const std::string& text,
        std::size_t,
        std::size_t,
        std::string& value) {
        value = text;
    }

    // Для остальных типов используется потоковое преобразование.
    template <typename T>
    static void convertValue(
        const std::string& text,
        std::size_t line,
        std::size_t column,
        T& value) {
        std::istringstream stream(text);

        if (!(stream >> value)) {
            throw makeError(
                line, column,
                "cannot convert value '" + text + "'");
        }

        stream >> std::ws;

        if (!stream.eof()) {
            throw makeError(
                line, column,
                "unexpected characters in value '" + text + "'");
        }
    }

    template <std::size_t Index>
    static typename std::enable_if<
        Index == sizeof...(Types), void>::type
    convertFields(
        const std::vector<std::string>&,
        value_type&,
        std::size_t) {
    }

    template <std::size_t Index>
    static typename std::enable_if<
        Index < sizeof...(Types), void>::type
    convertFields(
        const std::vector<std::string>& fields,
        value_type& values,
        std::size_t line) {
        convertValue(
            fields[Index], line, Index + 1,
            std::get<Index>(values));

        convertFields<Index + 1>(fields, values, line);
    }

    void readNext(Iterator& iterator) {
        std::vector<std::string> fields;
        const std::size_t record_line = current_line_;

        if (!readRecord(fields)) {
            iterator.parser_ = NULL;
            return;
        }

        if (fields.size() != sizeof...(Types)) {
            const std::size_t error_column =
                fields.size() < sizeof...(Types)
                    ? fields.size() + 1
                    : sizeof...(Types) + 1;

            throw makeError(
                record_line,
                error_column,
                "expected " + std::to_string(sizeof...(Types))
                    + " columns, got " + std::to_string(fields.size()));
        }

        value_type values;
        convertFields<0>(fields, values, record_line);

        iterator.current_ = values;
        iterator.position_ = ++position_counter_;
    }
};
