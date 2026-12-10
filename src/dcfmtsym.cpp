#include "main.hpp"
#include <pybind11/native_enum.h>
#include <pybind11/operators.h>
#include <pybind11/stl.h>
#include <unicode/dcfmtsym.h>

using namespace icu;

void init_dcfmtsym(py::module &m) {
  //
  // class icu::DecimalFormatSymbols
  //
  py::class_<DecimalFormatSymbols, UObject> dfs(m, "DecimalFormatSymbols",
                                                R"doc(
      Representation of the set of symbols required by :class:`DecimalFormat`
      for number formatting.
      )doc");

  //
  // enum icu::DecimalFormatSymbols::ENumberFormatSymbol
  //
  py::native_enum<DecimalFormatSymbols::ENumberFormatSymbol>(
      dfs, "ENumberFormatSymbol", "enum.IntEnum", R"doc(
Constants for specifying a number format symbol.
      )doc")
      .value("DECIMAL_SEPARATOR_SYMBOL",
             DecimalFormatSymbols::kDecimalSeparatorSymbol, R"doc(
             The decimal separator.
             )doc")
      .value("GROUPING_SEPARATOR_SYMBOL",
             DecimalFormatSymbols::kGroupingSeparatorSymbol, R"doc(
             The grouping separator.
             )doc")
      .value("PATTERN_SEPARATOR_SYMBOL",
             DecimalFormatSymbols::kPatternSeparatorSymbol, R"doc(
             The pattern separator.
             )doc")
      .value("PERCENT_SYMBOL", DecimalFormatSymbols::kPercentSymbol, R"doc(
             The percent sign.
             )doc")
      .value("ZERO_DIGIT_SYMBOL", DecimalFormatSymbols::kZeroDigitSymbol, R"doc(
             Zero.
             )doc")
      .value("DIGIT_SYMBOL", DecimalFormatSymbols::kDigitSymbol, R"doc(
             Character representing a digit in the pattern.
             )doc")
      .value("MINUS_SIGN_SYMBOL", DecimalFormatSymbols::kMinusSignSymbol, R"doc(
             The minus sign.
             )doc")
      .value("PLUS_SIGN_SYMBOL", DecimalFormatSymbols::kPlusSignSymbol, R"doc(
             The plus sign.
             )doc")
      .value("CURRENCY_SYMBOL", DecimalFormatSymbols::kCurrencySymbol, R"doc(
             The currency symbol.
             )doc")
      .value("INTL_CURRENCY_SYMBOL", DecimalFormatSymbols::kIntlCurrencySymbol,
             R"doc(
             The international currency symbol.
             )doc")
      .value("MONETARY_SEPARATOR_SYMBOL",
             DecimalFormatSymbols::kMonetarySeparatorSymbol, R"doc(
             The monetary separator.
             )doc")
      .value("EXPONENTIAL_SYMBOL", DecimalFormatSymbols::kExponentialSymbol,
             R"doc(
             The exponential symbol.
             )doc")
      .value("PER_MILL_SYMBOL", DecimalFormatSymbols::kPerMillSymbol, R"doc(
             Per mill symbol.
             )doc")
      .value("PAD_ESCAPE_SYMBOL", DecimalFormatSymbols::kPadEscapeSymbol, R"doc(
             Escape padding character.
             )doc")
      .value("INFINITY_SYMBOL", DecimalFormatSymbols::kInfinitySymbol, R"doc(
             Infinity symbol.
             )doc")
      .value("NAN_SYMBOL", DecimalFormatSymbols::kNaNSymbol, R"doc(
             NaN symbol.
             )doc")
      .value("SIGNIFICANT_DIGIT_SYMBOL",
             DecimalFormatSymbols::kSignificantDigitSymbol, R"doc(
             Significant digit symbol.
             )doc")
      .value("MONETARY_GROUPING_SEPARATOR_SYMBOL",
             DecimalFormatSymbols::kMonetaryGroupingSeparatorSymbol, R"doc(
             The monetary grouping separator.
             )doc")
      .value("ONE_DIGIT_SYMBOL", DecimalFormatSymbols::kOneDigitSymbol, R"doc(
             One.
             )doc")
      .value("TWO_DIGIT_SYMBOL", DecimalFormatSymbols::kTwoDigitSymbol, R"doc(
             Two.
             )doc")
      .value("THREE_DIGIT_SYMBOL", DecimalFormatSymbols::kThreeDigitSymbol,
             R"doc(
             Three.
             )doc")
      .value("FOUR_DIGIT_SYMBOL", DecimalFormatSymbols::kFourDigitSymbol, R"doc(
             Four.
             )doc")
      .value("FIVE_DIGIT_SYMBOL", DecimalFormatSymbols::kFiveDigitSymbol, R"doc(
             Five.
             )doc")
      .value("SIX_DIGIT_SYMBOL", DecimalFormatSymbols::kSixDigitSymbol, R"doc(
             Six.
             )doc")
      .value("SEVEN_DIGIT_SYMBOL", DecimalFormatSymbols::kSevenDigitSymbol,
             R"doc(
             Seven.
             )doc")
      .value("EIGHT_DIGIT_SYMBOL", DecimalFormatSymbols::kEightDigitSymbol,
             R"doc(
             Eight.
             )doc")
      .value("NINE_DIGIT_SYMBOL", DecimalFormatSymbols::kNineDigitSymbol, R"doc(
             Nine.
             )doc")
#if (U_ICU_VERSION_MAJOR_NUM >= 54)
      .value("EXPONENT_MULTIPLICATION_SYMBOL",
             DecimalFormatSymbols::kExponentMultiplicationSymbol, R"doc(
             Multiplication sign.
             )doc")
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)
      .value("FORMAT_SYMBOL_COUNT", DecimalFormatSymbols::kFormatSymbolCount,
             R"doc(
             Count symbol constants.
             )doc")
      .export_values()
      .finalize();

  //
  // class icu::DecimalFormatSymbols
  //
  dfs.def(
         // [1] DecimalFormatSymbols::DecimalFormatSymbols
         py::init([](const icupy::LocaleVariant &locale) {
           ErrorCode error_code;
           auto result = std::make_unique<DecimalFormatSymbols>(
               icupy::to_locale(locale), error_code);
           if (error_code.isFailure()) {
             throw icupy::ICUError(error_code);
           }
           return result;
         }),
         py::arg("locale"), R"doc(
      Initialize a :class:`!DecimalFormatSymbols` instance for the specified
      locale.
      )doc")
      .def(
          // [2] DecimalFormatSymbols::DecimalFormatSymbols
          py::init([](const icupy::LocaleVariant &locale,
                      const NumberingSystem &ns) {
            ErrorCode error_code;
            auto result = std::make_unique<DecimalFormatSymbols>(
                icupy::to_locale(locale), ns, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          }),
          py::arg("locale"), py::arg("ns"), R"doc(
      Initialize a :class:`!DecimalFormatSymbols` instance for the specified
      locale and numbering system.

      *locale* is the locale used to retrieve the symbols.

      *ns* is the numbering system to be used.
      :class:`NumberingSystem` will be used even if *locale* contains its own
      "numbers=xxxx" keyword.
      )doc")
      .def(
          // [3] DecimalFormatSymbols::DecimalFormatSymbols
          py::init([]() {
            ErrorCode error_code;
            auto result = std::make_unique<DecimalFormatSymbols>(error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          }),
          R"doc(
      Initialize a :class:`!DecimalFormatSymbols` instance with the default
      locale.
      )doc")
      .def(
          // [4] DecimalFormatSymbols::DecimalFormatSymbols
          py::init<const DecimalFormatSymbols &>(), py::arg("other"), R"doc(
      Initialize a :class:`!DecimalFormatSymbols` instance from a copy of
      *other*.
      )doc");

  dfs.def(
      "__eq__",
      [](const DecimalFormatSymbols &self, const DecimalFormatSymbols &other) {
        return self == other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* == *other*.
      )doc");

  dfs.def(
      "__ne__",
      [](const DecimalFormatSymbols &self, const DecimalFormatSymbols &other) {
        return self != other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* != *other*.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 52)
  dfs.def_static(
      "create_with_last_resort_data",
      []() {
        ErrorCode error_code;
        auto result =
            DecimalFormatSymbols::createWithLastResortData(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create a :class:`!DecimalFormatSymbols` instance with last-resort data.

      The last-resort symbols are similar to the root data symbols, except that
      the group separators are empty, the NaN symbols are U+FFFD rather than
      "NaN", and the :class:`UCurrencySpacing` patterns are empty.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 52)

  dfs.def("get_locale",
          py::overload_cast<>(&DecimalFormatSymbols::getLocale, py::const_),
          R"doc(
      Return the locale when this object was created.
      )doc")
      .def(
          "get_locale",
          [](const DecimalFormatSymbols &self, ULocDataLocaleType type) {
            ErrorCode error_code;
            auto result = self.getLocale(type, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          },
          py::arg("type"), R"doc(
      Return the locale of this object.
      )doc");

  dfs.def(
      "get_pattern_for_currency_spacing",
      [](const DecimalFormatSymbols &self, UCurrencySpacing type,
         bool before_currency) -> const UnicodeString & {
        ErrorCode error_code;
        auto &result = self.getPatternForCurrencySpacing(type, before_currency,
                                                         error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("type"), py::arg("before_currency"), R"doc(
      Return the pattern string for "CurrencySpacing" that can be applied to a
      currency format.

      *type* is the selector for the currency spacing to be retrieved.

      *before_currency* can be set to ``True`` to retrieve the pattern before
      the currency symbol, or ``False`` to retrieve the pattern after the
      currency symbol.
      )doc");

  dfs.def("get_symbol", &DecimalFormatSymbols::getSymbol, py::arg("symbol"),
          R"doc(
      Return the format symbol.
      )doc");

  dfs.def(
      "set_pattern_for_currency_spacing",
      [](DecimalFormatSymbols &self, UCurrencySpacing type,
         bool before_currency, const icupy::UnicodeStringVariant &pattern) {
        self.setPatternForCurrencySpacing(type, before_currency,
                                          icupy::to_unistr(pattern));
      },
      py::arg("type"), py::arg("before_currency"), py::arg("pattern"), R"doc(
      Set the pattern string for "CurrencySpacing" that can be applied to a
      currency format.

      *type* is the selector for the currency spacing to be set.

      *before_currency* can be set to ``True`` to set the pattern before
      the currency symbol, or ``False`` to set the pattern after the
      currency symbol.

      *pattern* is the pattern string to be set.
      )doc");

  dfs.def(
      "set_symbol",
      [](DecimalFormatSymbols &self,
         DecimalFormatSymbols::ENumberFormatSymbol symbol,
         const icupy::UnicodeStringVariant &value, bool propagate_digits) {
        self.setSymbol(symbol, icupy::to_unistr(value), propagate_digits);
      },
      py::arg("symbol"), py::arg("value"), py::arg("propagate_digits") = true,
      R"doc(
      Set the format symbols.

      *symbol* is the selector for the format symbol to be set.

      *value* is the format symbol to be set.

      *propagate_digits* can be set to ``True`` to automatically set the
      corresponding 1-9 digits when *symbol* is :attr:`ZERO_DIGIT_SYMBOL`, or
      ``False`` to not automatically set the corresponding 1-9 digits.
      )doc");
}
