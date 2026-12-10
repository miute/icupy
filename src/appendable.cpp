#include "main.hpp"
#include <unicode/appendable.h>

using namespace icu;

void init_appendable(py::module &m) {
  //
  // class icu::Appendable
  //
  py::class_<Appendable, UObject> app(m, "Appendable", R"doc(
      Base class for objects to which Unicode characters and strings can be
      appended.

      .. seealso::

         :class:`.UnicodeStringAppendable`
      )doc");

  //
  // class icu::UnicodeStringAppendable
  //
  py::class_<UnicodeStringAppendable, Appendable> usa(
      m, "UnicodeStringAppendable", R"doc(
      Implementation of :class:`Appendable` that writes to a
      :class:`UnicodeString`.
      )doc");

  //
  // class icu::Appendable
  //
  app.def(
      "append_code_point",
      [](Appendable &self, UChar32 c) -> bool {
        return self.appendCodePoint(c);
      },
      py::arg("c"), R"doc(
      Append the specified code point to this object;
      return ``True`` if successful, ``False`` otherwise.

      *c* is a code point and must be in [0, 0x10FFFF].
      )doc");

  app.def(
      "append_code_unit",
      [](Appendable &self, int16_t c) -> bool {
        return self.appendCodeUnit(c);
      },
      py::arg("c"), R"doc(
      Append the specified code unit to this object;
      return ``True`` if successful, ``False`` otherwise.

      *c* is a code unit and must be in [0, 0xFFFF].
      )doc");

  app.def(
      "append_string",
      [](Appendable &self, const std::u16string &s, int32_t length) -> bool {
        return self.appendString(s.data(), length);
      },
      py::arg("s"), py::arg("length") = -1, R"doc(
      Append the specified string to this object;
      return ``True`` if successful, ``False`` otherwise.

      *s* is the string to be appended.

      *length* is the length of *s*; can be set to -1 for a NUL-terminated
      string.
      )doc");

  app.def(
      "reserve_append_capacity",
      [](Appendable &self, int32_t append_capacity) -> bool {
        return self.reserveAppendCapacity(append_capacity);
      },
      py::arg("append_capacity"), R"doc(
      Reserve space for appending characters to this object;
      return ``True`` if successful, ``False`` otherwise.

      *append_capacity* is the estimated number of ``char16_t``\ s to be
      appended.
      )doc");

  //
  // class icu::UnicodeStringAppendable
  //
  usa.def(py::init<UnicodeString &>(), py::arg("s"), R"doc(
      Initialize a :class:`!UnicodeStringAppendable` instance.

      *s* is the string object to which this :class:`Appendable` will write.

      .. important::

         *s* must outlive this :class:`Appendable` object.
      )doc");
}
