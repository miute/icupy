#include "main.hpp"
#include <optional>
#include <pybind11/stl.h>
#include <unicode/format.h>

using namespace icu;

void init_format(py::module &m) {
  //
  // class icu::Format
  //
  py::class_<Format, UObject> fmt(m, "Format", R"doc(
      Abstract base class for all formats.

      .. seealso::

         :class:`DateFormat`
         :class:`DateIntervalFormat`
         :class:`MeasureFormat`
         :class:`MessageFormat`
         :class:`NumberFormat`
         :class:`PluralFormat`
         :class:`SelectFormat`
         :class:`TimeZoneFormat`
      )doc");

  fmt.def("__copy__", &Format::clone, R"doc(
      Return a copy of this formatter.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  fmt.def(
      "__deepcopy__",
      [](const Format &self, py::dict & /* memo */) { return self.clone(); },
      py::arg("memo"), R"doc(
      Return a copy of this formatter.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  fmt.def(
      "__eq__",
      [](const Format &self, const Format &other) { return self == other; },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* == *other*.
      )doc");

  fmt.def(
      "__ne__",
      [](const Format &self, const Format &other) { return self != other; },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* != *other*.
      )doc");

  fmt.def("clone", &Format::clone, R"doc(
      Return a copy of this formatter.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  fmt.def(
         "format",
         [](const Format &self, const Formattable &obj,
            UnicodeString &append_to, FieldPosition &pos) -> UnicodeString & {
           ErrorCode error_code;
           auto &result = self.format(obj, append_to, pos, error_code);
           if (error_code.isFailure()) {
             throw icupy::ICUError(error_code);
           }
           return result;
         },
         py::arg("obj"), py::arg("append_to"), py::arg("pos"), R"doc(
      Format an object as a string and append the result to *append_to*;
      return *append_to* itself.

      *obj* is an object to be formatted.

      *append_to* is a string object to which the formatted text will be
      appended.

      *pos* is a :class:`FieldPosition` object that identifies a field in the
      formatted text.
      On input, *pos* specify the field to be identified.
      On output, *pos* is updated to the position where that field first
      appears in the formatted text.
      )doc")
      .def(
          "format",
          [](const Format &self, const Formattable &obj,
             UnicodeString &append_to,
             std::optional<FieldPositionIterator *> &pos_iter)
              -> UnicodeString & {
            ErrorCode error_code;
            auto &result = self.format(obj, append_to,
                                       pos_iter.value_or(nullptr), error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          },
          py::arg("obj"), py::arg("append_to"), py::arg("pos_iter"), R"doc(
      Format an object as a string and append the result to *append_to*;
      return *append_to* itself.

      *obj* is an object to be formatted.

      *append_to* is a string object to which the formatted text will be
      appended.

      *pos_iter* is a :class:`FieldPositionIterator` object used to iterate
      over fields in the formatted text.
      )doc")
      .def(
          "format",
          [](const Format &self, const Formattable &obj,
             UnicodeString &append_to) -> UnicodeString & {
            ErrorCode error_code;
            auto &result = self.format(obj, append_to, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          },
          py::arg("obj"), py::arg("append_to"), R"doc(
      Format an object as a string and append the result to *append_to*;
      return *append_to* itself.

      *obj* is an object to be formatted.

      *append_to* is a string object to which the formatted text will be
      appended.
      )doc");

  fmt.def(
      "get_locale",
      [](const Format &self, ULocDataLocaleType type) {
        ErrorCode error_code;
        auto result = self.getLocale(type, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("type"), R"doc(
      Return the locale for this formatter.
      )doc");

  fmt.def(
         "parse_object",
         [](const Format &self, const icupy::UnicodeStringVariant &source,
            Formattable &result, ParsePosition &parse_pos) {
           self.parseObject(icupy::to_unistr(source), result, parse_pos);
         },
         py::arg("source"), py::arg("result"), py::arg("parse_pos"), R"doc(
      Parse a formatted string to produce a formattable object.

      *source* is a string to be parsed.

      *result* is a :class:`Formattable` object to receive the parsing result.
      If parsing fails, the contents of *result* are undefined.

      *parse_pos* is a :class:`ParsePosition` object used to keep track of the
      parsing position. On input, it indicates the start position for parsing
      the pattern. On output, it is updated to the position after the last
      parsed character. If parsing fails, *parse_pos* will remain unchanged.
      )doc")
      .def(
          "parse_object",
          [](const Format &self, const icupy::UnicodeStringVariant &source,
             Formattable &result) {
            ErrorCode error_code;
            self.parseObject(icupy::to_unistr(source), result, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
          },
          py::arg("source"), py::arg("result"), R"doc(
      Parse a formatted string to produce a formattable object.

      *source* is a string to be parsed.

      *result* is a :class:`Formattable` object to receive the parsing result.
      If parsing fails, the contents of *result* are undefined.
      )doc");
}
