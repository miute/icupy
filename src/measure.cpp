#include "main.hpp"
#include <pybind11/operators.h>
#include <unicode/curramt.h>
#include <unicode/measunit.h>
#include <unicode/measure.h>
#include <unicode/tmutamt.h>

using namespace icu;

void init_measure(py::module &m) {
  //
  // class icu::Measure
  //
  py::class_<Measure, UObject> meas(m, "Measure", R"doc(
      Class that represents an amount with a specified unit (a combination of a
      number and a unit).

      Instances of this class are immutable.

      .. seealso::

         :class:`CurrencyAmount`
         :class:`TimeUnitAmount`
      )doc");

  meas.def(py::init(
               [](const Formattable &number, const MeasureUnit *adopted_unit) {
                 ErrorCode error_code;
                 auto result = std::make_unique<Measure>(
                     number, adopted_unit->clone(), error_code);
                 if (error_code.isFailure()) {
                   throw icupy::ICUError(error_code);
                 }
                 return result;
               }),
           py::arg("number"), py::arg("adopted_unit").none(false), R"doc(
      Initialize a :class:`!Measure` instance with a numeric amount and a unit.

      *number* is a numeric object; ``number.is_numeric()`` must be ``True``.

      *adopted_unit* is a unit of measurement object.

      .. note::

         A instance of :class:`MeasureUnit` will be copied.
      )doc")
      .def(py::init<const Measure &>(), py::arg("other"), R"doc(
      Initialize a :class:`!Measure` instance from a copy of *other*.
      )doc");

  meas.def("__copy__", &Measure::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  meas.def(
      "__deepcopy__",
      [](const Measure &self, py::dict & /* memo */) { return self.clone(); },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  meas.def(
      "__eq__",
      [](const Measure &self, const UObject &other) { return self == other; },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* == *other*.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 74)
  meas.def(
      "__ne__",
      [](const Measure &self, const UObject &other) { return self != other; },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* != *other*.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 74)

  meas.def("clone", &Measure::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  meas.def("get_number", &Measure::getNumber, R"doc(
      Return the numeric value.
      )doc");

  meas.def("get_unit", &Measure::getUnit, R"doc(
      Return the unit.
      )doc");

  //
  // class icu::CurrencyAmount
  //
  py::class_<CurrencyAmount, Measure> ca(m, "CurrencyAmount", R"doc(
      Class that represents a currency amount.
      )doc");

  ca.def(
        py::init([](const Formattable &amount, const std::u16string &iso_code) {
          ErrorCode error_code;
          auto result = std::make_unique<CurrencyAmount>(
              amount, iso_code.data(), error_code);
          if (error_code.isFailure()) {
            throw icupy::ICUError(error_code);
          }
          return result;
        }),
        py::arg("amount"), py::arg("iso_code"), R"doc(
      Initialize a :class:`!CurrencyAmount` instance with a numeric amount and
      an ISO currency code.

      *amount* is a numeric object; ``amount.is_numeric()`` must be ``True``.

      *iso_code* is a three-letter ISO 4217 currency code; must be length 3.
      )doc")
      .def(py::init([](double amount, const std::u16string &iso_code) {
             ErrorCode error_code;
             auto result = std::make_unique<CurrencyAmount>(
                 amount, iso_code.data(), error_code);
             if (error_code.isFailure()) {
               throw icupy::ICUError(error_code);
             }
             return result;
           }),
           py::arg("amount"), py::arg("iso_code"), R"doc(
      Initialize a :class:`!CurrencyAmount` instance with a numeric amount and
      an ISO currency code.

      *amount* is an amount of the specified currency.

      *iso_code* is a three-letter ISO 4217 currency code; must be length 3.
      )doc")
      .def(py::init<const CurrencyAmount &>(), py::arg("other"), R"doc(
      Initialize a :class:`!CurrencyAmount` instance from a copy of *other*.
      )doc");

  ca.def("__copy__", &CurrencyAmount::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  ca.def(
      "__deepcopy__",
      [](const CurrencyAmount &self, py::dict & /* memo */) {
        return self.clone();
      },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  ca.def("clone", &CurrencyAmount::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  ca.def("get_currency", &CurrencyAmount::getCurrency, R"doc(
      Return the currency unit.
      )doc");

  ca.def("get_iso_currency", &CurrencyAmount::getISOCurrency, R"doc(
      Return the ISO currency code.
      )doc");

  //
  // class icu::TimeUnitAmount
  //
  py::class_<TimeUnitAmount, Measure> tua(m, "TimeUnitAmount", R"doc(
      Class that represents a duration combining a time unit and a number.
      )doc");

  tua.def(py::init([](const Formattable &number,
                      TimeUnit::UTimeUnitFields time_unit_field) {
            ErrorCode error_code;
            auto result = std::make_unique<TimeUnitAmount>(
                number, time_unit_field, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          }),
          py::arg("number"), py::arg("time_unit_field"), R"doc(
      Initialize a :class:`!TimeUnitAmount` instance with a numeric amount and
      a time unit.

      *number* is a numeric object; ``number.is_numeric()`` must be ``True``.

      *time_unit_field* is the measurement unit for time.
      )doc")
      .def(py::init(
               [](double amount, TimeUnit::UTimeUnitFields time_unit_field) {
                 ErrorCode error_code;
                 auto result = std::make_unique<TimeUnitAmount>(
                     amount, time_unit_field, error_code);
                 if (error_code.isFailure()) {
                   throw icupy::ICUError(error_code);
                 }
                 return result;
               }),
           py::arg("amount"), py::arg("time_unit_field"), R"doc(
      Initialize a :class:`!TimeUnitAmount` instance with a numeric amount and
      a time unit.

      *amount* is a numeric amount.

      *time_unit_field* is the measurement unit for time.
      )doc")
      .def(py::init<const TimeUnitAmount &>(), py::arg("other"), R"doc(
      Initialize a :class:`!TimeUnitAmount` instance from a copy of *other*.
      )doc");

  tua.def("__copy__", &TimeUnitAmount::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  tua.def(
      "__deepcopy__",
      [](const TimeUnitAmount &self, py::dict & /* memo */) {
        return self.clone();
      },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  tua.def("clone", &TimeUnitAmount::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  tua.def("get_time_unit", &TimeUnitAmount::getTimeUnit, R"doc(
      Return the time unit.
      )doc");

  tua.def("get_time_unit_field", &TimeUnitAmount::getTimeUnitField, R"doc(
      Return the time unit.
      )doc");
}
