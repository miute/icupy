#include "main.hpp"
#include <pybind11/stl.h>
#include <unicode/numsys.h>
#include <unicode/strenum.h>

using namespace icu;

void init_numsys(py::module &m) {
  //
  // class icu::NumberingSystem
  //
  py::class_<NumberingSystem, UObject> ns(m, "NumberingSystem", R"doc(
      Defines numbering systems.

      A numbering system describes the scheme by which numbers are to be
      presented to the end user.
      )doc");

  ns.def(py::init<const NumberingSystem &>(), py::arg("other"), R"doc(
      Initialize a :class:`!NumberingSystem` instance from a copy of *other*.
      )doc");

  ns.def_static(
        // [1] NumberingSystem::createInstance
        "create_instance",
        [](const icupy::LocaleVariant &locale) {
          ErrorCode error_code;
          auto result = NumberingSystem::createInstance(
              icupy::to_locale(locale), error_code);
          if (error_code.isFailure()) {
            throw icupy::ICUError(error_code);
          }
          return result;
        },
        py::arg("locale"), R"doc(
      Create a :class:`!NumberingSystem` instance associated with the specified
      locale.
      )doc")
      .def_static(
          // [2] NumberingSystem::createInstance
          "create_instance",
          [](int32_t radix, bool is_algorithmic,
             const icupy::UnicodeStringVariant &description) {
            ErrorCode error_code;
            auto result = NumberingSystem::createInstance(
                radix, is_algorithmic, icupy::to_unistr(description),
                error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          },
          py::arg("radix"), py::arg("is_algorithmic"), py::arg("description"),
          R"doc(
      Create a :class:`!NumberingSystem` instance with the specified radix,
      type, and description.

      *radix* is the base of the numbering system.

      *is_algorithmic* can be set to ``True`` if the numbering system is an
      algorithmic system, or ``False`` if it is a numeric system.

      *description* is a string representing a set of digits used in a numeric
      system, or the name of the RBNF rule set used in an algorithmic system.
      )doc")
      .def_static(
          // [3] NumberingSystem::createInstance
          "create_instance",
          []() {
            ErrorCode error_code;
            auto result = NumberingSystem::createInstance(error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          },
          R"doc(
      Create a :class:`!NumberingSystem` instance associated with the default
      locale.
      )doc");

  ns.def_static(
      "create_instance_by_name",
      [](const std::string &name) {
        ErrorCode error_code;
        auto result =
            NumberingSystem::createInstanceByName(name.data(), error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("name"), R"doc(
      Create a :class:`!NumberingSystem` instance from the predefined
      numbering system names specified in CLDR and known to the ICU, such as
      "latn", "arabext", and "hanidec".

      .. seealso::

         :meth:`.get_available_names`
      )doc");

  ns.def_static(
      "get_available_names",
      []() {
        ErrorCode error_code;
        auto result = NumberingSystem::getAvailableNames(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return a :class:`StringEnumeration` enumerating all the names of the
      numbering systems known to the ICU.
      )doc");

  ns.def("get_description", &NumberingSystem::getDescription, R"doc(
      Return the description of the numbering system.
      )doc");

  ns.def("get_name", &NumberingSystem::getName, R"doc(
      Return the name of the numbering system.
      )doc");

  ns.def("get_radix", &NumberingSystem::getRadix, R"doc(
      Return the radix of the numbering system.
      )doc");

  ns.def(
      "is_algorithmic",
      [](const NumberingSystem &self) -> bool { return self.isAlgorithmic(); },
      R"doc(
      Return ``True`` if the numbering system is algorithmic, ``False`` otherwise.
      )doc");
}
