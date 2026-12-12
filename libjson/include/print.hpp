#pragma once

#include "data.hpp"

#include <iomanip>
#include <ostream>
#include <string>
#include <type_traits>
#include <variant>

namespace json {

    // Recursively prints JSON data
    inline void write(
        std::ostream& out,
        Data const& value,
        int indent,
        int level
    ) {

        std::visit([&](auto const& item) {

            using T = std::decay_t<decltype(item)>;

            // Null
            if constexpr (std::is_same_v<T, Null>) {
                out << "null";
            }

            // Boolean
            else if constexpr (std::is_same_v<T, Boolean>) {
                out << (item ? "true" : "false");
            }

            // Number
            else if constexpr (std::is_same_v<T, Number>) {
                out << item;
            }

            // String
            else if constexpr (std::is_same_v<T, String>) {
                out << std::quoted(item);
            }

            // Array
            else if constexpr (std::is_same_v<T, Array>) {

                out << "[";

                for (std::size_t i = 0; i < item.size(); ++i) {

                    if (i > 0) {
                        out << ",";
                    }

                    if (indent > 0) {
                        out << "\n"
                            << std::string(
                                (level + 1) * indent, ' '
                            );
                    }

                    write(out, item[i], indent, level + 1);
                }

                if (indent > 0 && !item.empty()) {
                    out << "\n"
                        << std::string(level * indent, ' ');
                }

                out << "]";
            }

            // Object
            else if constexpr (std::is_same_v<T, Object>) {

                out << "{";

                std::size_t count = 0;

                for (auto const& [key, val] : item) {

                    if (count > 0) {
                        out << ",";
                    }

                    if (indent > 0) {
                        out << "\n"
                            << std::string(
                                (level + 1) * indent, ' '
                            );
                    }

                    out << std::quoted(key);

                    out << (indent > 0 ? ": " : ":");

                    write(out, val, indent, level + 1);

                    ++count;
                }

                if (indent > 0 && !item.empty()) {
                    out << "\n"
                        << std::string(level * indent, ' ');
                }

                out << "}";
            }

        }, value.variant());
    }


    // Compact printing
    inline std::ostream& operator<<(
        std::ostream& out,
        Data const& value
    ) {
        write(out, value, 0, 0);
        return out;
    }


    // Pretty-printing manipulator
    struct Format {
        Data const& value;
        int indent;
    };


    inline Format format(Data const& value, int indent = 0) {
        return Format{value, indent};
    }


    inline std::ostream& operator<<(
        std::ostream& out,
        Format const& formatted
    ) {
        write(
            out,
            formatted.value,
            formatted.indent,
            0
        );

        return out;
    }

}