#include <string_view>

template<typename EnumType, EnumType valid_type, typename ValueType>
struct ResultType {
    ValueType value = static_cast<ValueType>(valid_type);

    constexpr ResultType() {}

    constexpr ResultType(ValueType value) : value(value) {}
    constexpr ResultType(EnumType type)   : value(static_cast<ValueType>(type)) {}

    constexpr ValueType get_value() const { return this->value; }

    constexpr bool operator == (ValueType value) const { return this->value == value; }
    constexpr bool operator == (EnumType  type)  const { return this->value == static_cast<ValueType>(type); }

    constexpr bool is_valid()   const { return this->value == static_cast<ValueType>(valid_type); }
    constexpr bool is_invalid() const { return !this->is_valid(); }

    constexpr std::string_view get_name() const;
};

template<typename ValidValueType, ValidValueType default_valid_value, typename EnumType, EnumType valid_optional_type, typename OptionalValueType>
struct OptionalResultType {
    using ResultType = ::ResultType<EnumType, valid_optional_type, OptionalValueType>;

    bool              is_optional;
    ValidValueType    valid_value    = default_valid_value;
    OptionalValueType optional_value = static_cast<OptionalValueType>(valid_optional_type);

    constexpr OptionalResultType() {}

    constexpr OptionalResultType(ValidValueType valid_value) : is_optional(false), valid_value(valid_value),         optional_value(static_cast<OptionalValueType>(valid_optional_type)) {}
    constexpr OptionalResultType(ResultType     result)      : is_optional(true),  valid_value(default_valid_value), optional_value(result.value)                                        {}
    constexpr OptionalResultType(EnumType       type)        : is_optional(true),  valid_value(default_valid_value), optional_value(static_cast<OptionalValueType>(type))                {}

    constexpr bool is_invalid() const { return is_optional; }
    constexpr bool is_valid()   const { return !is_optional; }

    constexpr ValidValueType get_value()  { return this->valid_value; }
    constexpr ResultType     get_result() { return this->optional_value; }
};