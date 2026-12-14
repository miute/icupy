#include "main.hpp"
#include <pybind11/native_enum.h>
#include <pybind11/operators.h>
#include <pybind11/stl.h>
#include <unicode/basictz.h>
#include <unicode/calendar.h>
#include <unicode/curramt.h>
#include <unicode/dtintrv.h>
#include <unicode/fmtable.h>
#include <unicode/tmutamt.h>

using namespace icu;

void init_fmtable(py::module &m, py::class_<Formattable, UObject> &fmt) {
  //
  // enum icu::Formattable::ISDATE
  //
  py::native_enum<Formattable::ISDATE>(fmt, "ISDATE", "enum.IntEnum", R"doc(
This enum is only used to let callers distinguish between the
``Formattable(UDate)`` constructor and the ``Formattable(double)`` constructor;
the compiler cannot distinguish the signatures, since ``UDate`` is currently
typedefed to be either ``double`` or ``long``.

If ``UDate`` is changed later to be a bonafide class or struct, then we no
longer need this enum.
      )doc")
      .value("IS_DATE", Formattable::ISDATE::kIsDate, R"doc(
             Selector indicating that the ``Formattable(UDate)`` constructor is
             being called.
             )doc")
      .export_values()
      .finalize();

  //
  // enum icu::Formattable::Type
  //
  py::native_enum<Formattable::Type>(fmt, "Type", "enum.IntEnum", R"doc(
Selector for flavor of data type contained within a :class:`!Formattable`
object.

:class:`!Formattable` is a union of several different types, and at any time
contains exactly one type.
      )doc")
      .value("DATE", Formattable::Type::kDate, R"doc(
             Selector indicating a ``UDate`` value.

             Use :meth:`~icupy.icu.Formattable.get_date` to retrieve the value.
             )doc")
      .value("DOUBLE", Formattable::Type::kDouble, R"doc(
             Selector indicating a ``double`` value.

             Use :meth:`~icupy.icu.Formattable.get_double` to retrieve the
             value.
             )doc")
      .value("LONG", Formattable::Type::kLong, R"doc(
             Selector indicating a 32-bit integer value.

             Use :meth:`~icupy.icu.Formattable.get_long` to retrieve the value.
             )doc")
      .value("STRING", Formattable::Type::kString, R"doc(
             Selector indicating a :class:`~icupy.icu.UnicodeString` value.

             Use :meth:`~icupy.icu.Formattable.get_string` to retrieve the
             value.
             )doc")
      .value("ARRAY", Formattable::Type::kArray, R"doc(
             Selector indicating an array of :class:`!Formattable` objects.

             Use :meth:`~icupy.icu.Formattable.get_array` to retrieve the
             value.
             )doc")
      .value("INT64", Formattable::Type::kInt64, R"doc(
             Selector indicating a 64-bit integer value.

             Use :meth:`~icupy.icu.Formattable.get_int64` to retrieve the
             value.
             )doc")
      .value("OBJECT", Formattable::Type::kObject, R"doc(
             Selector indicating a :class:`~icupy.icu.UObject` value.

             Use :meth:`~icupy.icu.Formattable.get_object` to retrieve the
             value.
             )doc")
      .export_values()
      .finalize();

  //
  // class icu::Formattable
  //
  fmt.def(py::init<>(), R"doc(
      Initialize a :class:`!Formattable` instance with a default value of 0 and
      type :attr:`.LONG`.
      )doc")
      .def(py::init<UDate, Formattable::ISDATE>(), py::arg("d"),
           py::arg("flag"), R"doc(
      Initialize a :class:`!Formattable` instance with a ``UDate`` value.

      *d* is the time in milliseconds.

      *flag* must be :attr:`.IS_DATE`.
      )doc")
      .def(py::init<double>(), py::arg("d").noconvert(), R"doc(
      Initialize a :class:`!Formattable` instance with a ``double`` value.
      )doc")
      .def(py::init<int32_t>(), py::arg("l"), R"doc(
      Initialize a :class:`!Formattable` instance with a 32-bit integer value.
      )doc")
      .def(py::init<int64_t>(), py::arg("ll"), R"doc(
      Initialize a :class:`!Formattable` instance with a 64-bit integer value.
      )doc")
      .def(
          // [7] Formattable::Formattable(StringPiece number,
          //                              UErrorCode &status)
          py::init([](const std::string &number) {
            ErrorCode error_code;
            auto result = std::make_unique<Formattable>(number, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          }),
          py::arg("number"), R"doc(
      Initialize a :class:`!Formattable` instance with a decimal number in
      string form.

      *number* is an unformatted (non-localized) string representation of a
      decimal number.
      The syntax of the decimal number is as defined in the
      `Decimal Arithmetic Specification <http://speleotrove.com/decimal>`__.
      )doc")
      .def(py::init<const UnicodeString &>(), py::arg("str_to_copy"), R"doc(
      Initialize a :class:`!Formattable` instance from a
      :class:`UnicodeString` object.

      .. note::

         An instance of :class:`UnicodeString` will be copied.
      )doc")
      .def(py::init<const Formattable &>(), py::arg("other"), R"doc(
      Initialize a :class:`!Formattable` instance from a copy of *other*.
      )doc")
      .def(py::init([](const std::vector<Formattable> &array_to_copy,
                       int32_t count) {
             if (count == -1) {
               count = static_cast<int32_t>(array_to_copy.size());
             }
             return std::make_unique<Formattable>(array_to_copy.data(), count);
           }),
           py::arg("array_to_copy"), py::arg("count") = -1, R"doc(
      Initialize a :class:`!Formattable` instance from a list of
      :class:`!Formattable` objects.

      *array_to_copy* is a list of :class:`!Formattable` objects.

      *count* is the number of elements in *array_to_copy*; can be set to -1
      for the entire list.

      .. note::

         Each :class:`!Formattable` object in the list will be copied.
      )doc")
      // FIXME: Implement "icu::Formattable::Formattable(
      //  UObject *objectToAdopt)".
      .def(py::init([](const Calendar *object_to_adopt) {
             return std::make_unique<Formattable>(object_to_adopt->clone());
           }),
           py::arg("object_to_adopt").none(false), R"doc(
      Initialize a :class:`!Formattable` instance from a
      :class:`Calendar` object.

      .. note::

         An instance of :class:`Calendar` will be copied.
      )doc")
      .def(py::init([](const DateInterval *object_to_adopt) {
             return std::make_unique<Formattable>(object_to_adopt->clone());
           }),
           py::arg("object_to_adopt").none(false), R"doc(
      Initialize a :class:`!Formattable` instance from a
      :class:`DateInterval` object.

      .. note::

         An instance of :class:`DateInterval` will be copied.
      )doc")
      .def(py::init([](const Measure *object_to_adopt) {
             return std::make_unique<Formattable>(object_to_adopt->clone());
           }),
           py::arg("object_to_adopt").none(false), R"doc(
      Initialize a :class:`!Formattable` instance from a
      :class:`Measure` object.

      .. note::

         An instance of :class:`Measure` will be copied.
      )doc")
      .def(py::init([](const TimeZone *object_to_adopt) {
             return std::make_unique<Formattable>(object_to_adopt->clone());
           }),
           py::arg("object_to_adopt").none(false), R"doc(
      Initialize a :class:`!Formattable` instance from a
      :class:`TimeZone` object.

      .. note::

         An instance of :class:`TimeZone` will be copied.
      )doc");

  fmt.def("__copy__", &Formattable::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  fmt.def(
      "__deepcopy__",
      [](const Formattable &self, py::dict & /* memo */) {
        return self.clone();
      },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  fmt.def(
      "__eq__",
      [](const Formattable &self, const Formattable &other) {
        return self == other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* == *other*.
      )doc");

  fmt.def(
      "__getitem__",
      [](Formattable &self, int32_t index) -> const Formattable * {
        int32_t count;
        ErrorCode error_code;
        auto p = self.getArray(count, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        auto actual_index = index;
        if (actual_index < 0) {
          actual_index += count;
        }
        if (actual_index < 0 || actual_index >= count) {
          throw py::index_error("array index out of range: " +
                                std::to_string(index));
        }
        return p + actual_index;
      },
      py::return_value_policy::reference, py::arg("index"), R"doc(
      Return the element at the specified index in the array.

      .. note::

         The data type must be :attr:`.ARRAY`.

      .. seealso::

         :meth:`.get_array`
         :meth:`.get_type`
      )doc");

  fmt.def(
      "__ne__",
      [](const Formattable &self, const Formattable &other) {
        return self != other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* != *other*.
      )doc");

  // FIXME: Implement "void icu::Formattable::adoptArray(Formattable *array,
  //  int32_t count)".

  fmt.def(
         "adopt_object",
         [](Formattable &self, const Calendar *object_to_adopt) {
           self.adoptObject(object_to_adopt->clone());
         },
         py::arg("object_to_adopt").none(false), R"doc(
      Set the :class:`Calendar` object and change the data type to
      :attr:`.OBJECT`.

      .. note::

         An instance of :class:`Calendar` will be copied.
      )doc")
      .def(
          "adopt_object",
          [](Formattable &self, const DateInterval *object_to_adopt) {
            self.adoptObject(object_to_adopt->clone());
          },
          py::arg("object_to_adopt").none(false), R"doc(
      Set the :class:`DateInterval` object and change the data type to
      :attr:`.OBJECT`.

      .. note::

         An instance of :class:`DateInterval` will be copied.
      )doc")
      .def(
          "adopt_object",
          [](Formattable &self, const Measure *object_to_adopt) {
            self.adoptObject(object_to_adopt->clone());
          },
          py::arg("object_to_adopt").none(false), R"doc(
      Set the :class:`Measure` object and change the data type to
      :attr:`.OBJECT`.

      .. note::

         An instance of :class:`Measure` will be copied.
      )doc")
      .def(
          "adopt_object",
          [](Formattable &self, const TimeZone *object_to_adopt) {
            self.adoptObject(object_to_adopt->clone());
          },
          py::arg("object_to_adopt").none(false), R"doc(
      Set the :class:`TimeZone` object and change the data type to
      :attr:`.OBJECT`.

      .. note::

         An instance of :class:`TimeZone` will be copied.
      )doc");

  // FIXME: Implement "void icu::Formattable::adoptString(UnicodeString
  //  *stringToAdopt)".

  fmt.def("clone", &Formattable::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  // TODO: Implement "const Formattable
  //  *icu::Formattable::fromUFormattable(const UFormattable *fmt)".

  // TODO: Implement "Formattable
  //  *icu::Formattable::fromUFormattable(UFormattable *fmt)".

  fmt.def(
      "get_array",
      [](const Formattable &self) {
        int32_t count;
        ErrorCode error_code;
        auto p = self.getArray(count, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        std::vector<const Formattable *> result(count, nullptr);
        for (int32_t i = 0; i < count; ++i) {
          result[i] = p + i;
        }
        return result;
      },
      py::return_value_policy::reference, R"doc(
      Return a list of :class:`!Formattable` objects.

      .. note::

         The data type must be :attr:`.ARRAY`.

      .. seealso::

         :meth:`.__getitem__`
         :meth:`.get_type`
      )doc");

  fmt.def(
      "get_date",
      [](const Formattable &self) {
        ErrorCode error_code;
        auto result = self.getDate(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the ``UDate`` value (time in milliseconds).

      .. note::

         The data type must be :attr:`.DATE`.

      .. seealso::

         :meth:`.get_type`
      )doc");

  fmt.def(
      "get_decimal_number",
      [](Formattable &self) {
        ErrorCode error_code;
        auto str = self.getDecimalNumber(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return py::str(str.data());
      },
      R"doc(
      Return the decimal number as a string.

      .. note::

         The data type must be a numeric type.

      .. note::

         This method is not thread-safe.

      .. seealso::

         :meth:`.get_type`
         :meth:`.is_numeric`
      )doc");

  fmt.def(
      "get_double",
      [](const Formattable &self) {
        ErrorCode error_code;
        auto result = self.getDouble(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the ``double`` value.

      .. note::

         - If the data type is :attr:`.LONG` or :attr:`.INT64`, a conversion
           will be performed with possible loss of precision.
         - If the data type is :attr:`.OBJECT` and the object is a
           :class:`Measure`, the result of
           ``get_number().get_double()`` will be returned.

      .. seealso::

         :meth:`.get_type`
      )doc");

  fmt.def(
      "get_int64",
      [](const Formattable &self) {
        ErrorCode error_code;
        auto result = self.getInt64(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the 64-bit integer value.

      .. note::

         - If the data type is a numeric type, the magnitude must fit in a
           64-bit integer type. If the magnitude fits in a 64-bit integer type,
           a cast conversion is performed with the fractional part truncated.
         - If the data type is :attr:`.OBJECT` and the object is a
           :class:`Measure`, the result of
           ``get_number().get_int64()`` will be returned.

      .. seealso::

         :meth:`.get_type`
         :meth:`.is_numeric`
      )doc");

  fmt.def(
      "get_long",
      [](const Formattable &self) {
        ErrorCode error_code;
        auto result = self.getLong(static_cast<UErrorCode &>(error_code));
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the ``long`` value.

      .. note::

         - If the data type is a numeric type, the magnitude must fit in
           ``long``. If the magnitude fits in ``long``, a cast conversion is
           performed with the fractional part truncated.
         - If the data type is :attr:`.OBJECT` and the object is a
           :class:`Measure`, the result of
           ``get_number().get_long()`` will be returned.

      .. seealso::

         :meth:`.get_type`
         :meth:`.is_numeric`
      )doc");

  fmt.def(
      "get_object",
      [](const Formattable &self)
          -> std::variant<const BasicTimeZone *, const Calendar *,
                          const DateInterval *, const Measure *,
                          const UObject *, std::nullptr_t> {
        auto obj = self.getObject();
        if (!obj) {
          return nullptr;
        }
        auto calendar = dynamic_cast<const Calendar *>(obj);
        if (calendar) {
          return calendar;
        }
        auto dtintrv = dynamic_cast<const DateInterval *>(obj);
        if (dtintrv) {
          return dtintrv;
        }
        auto measure = dynamic_cast<const Measure *>(obj);
        if (measure) {
          return measure;
        }
        auto basictz = dynamic_cast<const BasicTimeZone *>(obj);
        if (basictz) {
          return basictz;
        }
        return obj;
      },
      py::return_value_policy::reference, R"doc(
      Return an object if the data type is :attr:`.OBJECT`, ``None`` otherwise.
      )doc");

  fmt.def(
         "get_string",
         [](const Formattable &self) -> const UnicodeString & {
           ErrorCode error_code;
           auto &result = self.getString(error_code);
           if (error_code.isFailure()) {
             throw icupy::ICUError(error_code);
           }
           return result;
         },
         R"doc(
      Return the string value.

      .. note::

         The data type must be :attr:`.STRING`.

      .. seealso::

         :meth:`.get_type`
      )doc")
      .def(
          "get_string",
          [](const Formattable &self,
             UnicodeString &result) -> UnicodeString & {
            ErrorCode error_code;
            auto &value = self.getString(result, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return value;
          },
          py::arg("result"), R"doc(
      Retrieve the string value, store it in *result*, and return *result*
      itself.

      *result* is a string object to receive the string value.

      .. note::

         The data type must be :attr:`.STRING`.

      .. seealso::

         :meth:`.get_type`
      )doc");

  fmt.def("get_type", &Formattable::getType, R"doc(
      Return the data type.
      )doc");

  fmt.def(
      "is_numeric",
      [](const Formattable &self) -> bool { return self.isNumeric(); }, R"doc(
      Return ``True`` if the data type is :attr:`.DOUBLE`, :attr:`.LONG`, or
      :attr:`.INT64`; otherwise, return ``False``.

      .. seealso::

         :meth:`.get_type`
      )doc");

  fmt.def(
      "set_array",
      [](Formattable &self, const std::vector<Formattable> &array,
         int32_t count) {
        if (count == -1) {
          count = static_cast<int32_t>(array.size());
        }
        self.setArray(array.data(), count);
      },
      py::arg("array"), py::arg("count") = -1, R"doc(
      Set a list of :class:`!Formattable` objects and change the data type to
      :attr:`.ARRAY`.

      *array* is a list of :class:`!Formattable` objects.

      *count* is the number of elements in *array*; can be set to -1 for the
      entire list.

      .. note::

         Each :class:`!Formattable` object in the list will be copied.
      )doc");

  fmt.def("set_date", &Formattable::setDate, py::arg("d"), R"doc(
      Set the ``UDate`` value (time in milliseconds) and change the data type
      to :attr:`.DATE`.
      )doc");

  fmt.def(
      "set_decimal_number",
      [](Formattable &self, const std::string &number_string) {
        ErrorCode error_code;
        self.setDecimalNumber(number_string, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
      },
      py::arg("number_string"), R"doc(
      Set the numeric value from a decimal number string and change the data
      type to a numeric type appropriate for that value.

      *number_string* is an unformatted (non-localized) string representation
      of a decimal number.
      The syntax of the decimal number is as defined in the
      `Decimal Arithmetic Specification <http://speleotrove.com/decimal>`__.
      )doc");

  fmt.def("set_double", &Formattable::setDouble, py::arg("d"), R"doc(
      Set the ``double`` value and change the data type to :attr:`.DOUBLE`.
      )doc");

  fmt.def("set_int64", &Formattable::setInt64, py::arg("ll"), R"doc(
      Set the 64-bit integer value and change the data type to :attr:`.INT64`.
      )doc");

  fmt.def("set_long", &Formattable::setLong, py::arg("l"), R"doc(
      Set the ``long`` value and change the data type to :attr:`.LONG`.
      )doc");

  fmt.def(
      "set_string",
      [](Formattable &self, const icupy::UnicodeStringVariant &string_to_copy) {
        self.setString(icupy::to_unistr(string_to_copy));
      },
      py::arg("string_to_copy"), R"doc(
      Set the string value and change the data type to :attr:`.STRING`.
      )doc");

  // TODO: Implement "UFormattable *icu::Formattable::toUFormattable()".

  // TODO: Implement "const UFormattable *icu::Formattable::toUFormattable()
  //  const".
}
