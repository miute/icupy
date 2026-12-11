#include "main.hpp"
#include <pybind11/operators.h>
#include <pybind11/stl.h>
#include <unicode/strenum.h>

using namespace icu;

void init_strenum(py::module &m) {
  //
  // class icu::StringEnumeration
  //
  py::class_<StringEnumeration, UObject> se(m, "StringEnumeration", R"doc(
      Iterator for strings.
      )doc");

  se.def("__copy__", &StringEnumeration::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  se.def(
      "__deepcopy__",
      [](const StringEnumeration &self, py::dict & /* memo */) {
        return self.clone();
      },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  se.def(
      "__eq__",
      [](const StringEnumeration &self, const StringEnumeration &other) {
        return self == other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* == *other*.
      )doc");

  se.def(
      "__iter__",
      [](StringEnumeration &self) -> StringEnumeration & {
        ErrorCode error_code;
        self.reset(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return self;
      },
      R"doc(
      Return the iterator object.

      The iterator is reset to start.

      .. seealso::

         :meth:`.__next__`
      )doc");

  se.def(
      "__len__",
      [](const StringEnumeration &self) {
        ErrorCode error_code;
        auto result = self.count(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the number of elements that the iterator traverses.

      This is equivalent to calling :meth:`.count`.
      )doc");

  se.def(
      "__ne__",
      [](const StringEnumeration &self, const StringEnumeration &other) {
        return self != other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* != *other*.
      )doc");

  se.def(
      "__next__",
      [](StringEnumeration &self) {
        ErrorCode error_code;
        auto result = self.next(nullptr, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        } else if (result == nullptr) {
          throw py::stop_iteration();
        }
        return result;
      },
      R"doc(
      Return the next string from the iterator.

      .. seealso::

         :meth:`.next`
      )doc");

  se.def("clone", &StringEnumeration::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

  se.def(
      "count",
      [](const StringEnumeration &self) {
        ErrorCode error_code;
        auto result = self.count(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the number of elements that the iterator traverses.

      .. seealso::

         :meth:`.__len__`
      )doc");

  se.def(
      "next",
      [](StringEnumeration &self)
          -> std::variant<const char *, std::nullptr_t> {
        ErrorCode error_code;
        auto result = self.next(nullptr, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the next string from the iterator, or ``None`` if there are no
      more elements.

      .. seealso::

         :meth:`.__next__`
         :meth:`.snext`
      )doc");

  se.def(
      "reset",
      [](StringEnumeration &self) {
        ErrorCode error_code;
        self.reset(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
      },
      R"doc(
      Reset the iterator to start.
      )doc");

  se.def(
      "snext",
      [](StringEnumeration &self)
          -> std::variant<const UnicodeString *, std::nullptr_t> {
        ErrorCode error_code;
        auto result = self.snext(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::return_value_policy::reference,
      R"doc(
      Return the next string from the iterator, or ``None`` if there are no
      more elements.

      .. seealso::

         :meth:`.next`
      )doc");

  se.def(
      "unext",
      [](StringEnumeration &self)
          -> std::variant<const char16_t *, std::nullptr_t> {
        ErrorCode error_code;
        auto result = self.unext(nullptr, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the next string from the iterator, or ``None`` if there are no
      more elements.

      This is equivalent to calling :meth:`.next`.

      .. seealso::

         :meth:`.next`
         :meth:`.snext`
      )doc");
}
