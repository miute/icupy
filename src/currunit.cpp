#include "main.hpp"
#include <unicode/currunit.h>

using namespace icu;

void init_currunit(py::module &m) {
  //
  // class icu::CurrencyUnit
  //
  py::class_<CurrencyUnit, MeasureUnit> cu(m, "CurrencyUnit", R"doc(
      Currency unit, such as USD (U.S. dollar) or JPY (Japanese yen).
      )doc");

  cu.def(py::init([](const std::u16string &iso_code) {
           ErrorCode error_code;
           auto result =
               std::make_unique<CurrencyUnit>(iso_code.data(), error_code);
           if (error_code.isFailure()) {
             throw icupy::ICUError(error_code);
           }
           return result;
         }),
         py::arg("iso_code"), R"doc(
      Initialize a :class:`!CurrencyUnit` instance with the specified ISO
      currency code.

      *iso_code* is a three-letter ISO 4217 currency code; must be length 3.
      If invalid, the currency is initialized to "XXX" (no currency).
      )doc")
      .def(py::init<const CurrencyUnit &>(), py::arg("other"), R"doc(
      Initialize a :class:`!CurrencyUnit` instance from a copy of *other*.
      )doc");

  cu.def("__copy__", &CurrencyUnit::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  cu.def(
      "__deepcopy__",
      [](const CurrencyUnit &self, py::dict & /* memo */) {
        return self.clone();
      },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  cu.def("clone", &CurrencyUnit::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  cu.def("get_iso_currency", &CurrencyUnit::getISOCurrency, R"doc(
      Return the ISO currency code.
      )doc");
}
