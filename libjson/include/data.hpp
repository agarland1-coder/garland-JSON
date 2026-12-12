#pragma once

#include <compare>
#include <concepts>
#include <map>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace json {

    // Individual JSON types
    class Data;

    using Null = std::monostate;
    inline constexpr Null null{};

    using Boolean = bool;
    using Number = double;
    using String = std::string;
    using Array = std::vector<Data>;
    using Object = std::map<std::string, Data>;


    // Combined JSON data type
    class Data {
    public:

        using Variant = std::variant<
            Null,
            Boolean,
            Number,
            String,
            Array,
            Object
        >;

        // Default constructor: creates null
        Data() = default;

        // Constructors
        Data(Null value) : data{value} {}

        template<std::same_as<bool> B>
        Data(B value) : data{value} {}

        Data(Number value) : data{value} {}

        Data(String const& value) : data{value} {}
        Data(String&& value) : data{std::move(value)} {}

        Data(char const* value) : data{String{value}} {}

        Data(Array const& value) : data{value} {}
        Data(Array&& value) : data{std::move(value)} {}

        Data(Object const& value) : data{value} {}
        Data(Object&& value) : data{std::move(value)} {}


        // Assignment operators
        Data& operator=(Null value) {
            data = value;
            return *this;
        }

        template<std::same_as<bool> B>
        Data& operator=(B value) {
            data = value;
            return *this;
        }

        Data& operator=(Number value) {
            data = value;
            return *this;
        }

        Data& operator=(String const& value) {
            data = value;
            return *this;
        }

        Data& operator=(String&& value) {
            data = std::move(value);
            return *this;
        }

        Data& operator=(char const* value) {
            data = String{value};
            return *this;
        }

        Data& operator=(Array const& value) {
            data = value;
            return *this;
        }

        Data& operator=(Array&& value) {
            data = std::move(value);
            return *this;
        }

        Data& operator=(Object const& value) {
            data = value;
            return *this;
        }

        Data& operator=(Object&& value) {
            data = std::move(value);
            return *this;
        }


        // Comparison operators
        bool operator==(Data const&) const = default;

        std::partial_ordering operator<=>(Data const&) const = default;


        // Variant getters
        Variant& variant() & {
            return data;
        }

        Variant const& variant() const& {
            return data;
        }

        Variant&& variant() && {
            return std::move(data);
        }


    private:
        Variant data;
    };


    // Checks whether Data contains a particular type
    template<typename T>
    bool is(Data const& value) {
        return std::holds_alternative<T>(value.variant());
    }


    // Retrieves the stored value
    template<typename T>
    T& as(Data& value) {
        return std::get<T>(value.variant());
    }

    template<typename T>
    T const& as(Data const& value) {
        return std::get<T>(value.variant());
    }

    template<typename T>
    T&& as(Data&& value) {
        return std::get<T>(std::move(value).variant());
    }

}