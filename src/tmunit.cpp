#include "main.hpp"
#include <pybind11/native_enum.h>
#include <unicode/tmunit.h>

using namespace icu;

void init_tmunit(py::module &m) {
  //
  // class icu::TimeUnit
  //
  py::class_<TimeUnit, MeasureUnit> tu(m, "TimeUnit", R"doc(
      Measurement unit for time units.
      )doc");

  //
  // enum icu::TimeUnit::UTimeUnitFields
  //
  py::native_enum<TimeUnit::UTimeUnitFields>(tu, "UTimeUnitFields",
                                             "enum.IntEnum",
                                             R"doc(
Constants for all the time units we supported.
      )doc")
      .value("UTIMEUNIT_YEAR", TimeUnit::UTIMEUNIT_YEAR, "")
      .value("UTIMEUNIT_MONTH", TimeUnit::UTIMEUNIT_MONTH, "")
      .value("UTIMEUNIT_DAY", TimeUnit::UTIMEUNIT_DAY, "")
      .value("UTIMEUNIT_WEEK", TimeUnit::UTIMEUNIT_WEEK, "")
      .value("UTIMEUNIT_HOUR", TimeUnit::UTIMEUNIT_HOUR, "")
      .value("UTIMEUNIT_MINUTE", TimeUnit::UTIMEUNIT_MINUTE, "")
      .value("UTIMEUNIT_SECOND", TimeUnit::UTIMEUNIT_SECOND, "")
      .export_values()
      .finalize();

  //
  // class icu::TimeUnit
  //
  tu.def(py::init<const TimeUnit &>(), py::arg("other"), R"doc(
      Initialize a :class:`!TimeUnit` instance from a copy of *other*.
      )doc");

  tu.def("__copy__", &TimeUnit::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  tu.def(
      "__deepcopy__",
      [](const TimeUnit &self, py::dict & /* memo */) { return self.clone(); },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  tu.def("clone", &TimeUnit::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  tu.def_static(
      "create_instance",
      [](TimeUnit::UTimeUnitFields time_unit_field) {
        ErrorCode error_code;
        auto result = TimeUnit::createInstance(time_unit_field, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("time_unit_field"), R"doc(
      Create a :class:`!TimeUnit` instance with the specified time unit.
      )doc");

  tu.def("get_time_unit_field", &TimeUnit::getTimeUnitField, R"doc(
      Return the time unit.
      )doc");
}
