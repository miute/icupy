#include "main.hpp"

#if (U_ICU_VERSION_MAJOR_NUM >= 72)
#include <unicode/displayoptions.h>
#endif // (U_ICU_VERSION_MAJOR_NUM >= 72)

using namespace icu;

void init_displayoptions(py::module &m) {
#if (U_ICU_VERSION_MAJOR_NUM >= 72)
  //
  // class icu::DisplayOptions
  //
  py::class_<DisplayOptions> ops(m, "DisplayOptions", R"doc(
      Represents all display options supported by CLDR, such as grammatical
      cases, noun classes, etc.

      .. rubric:: Examples

      .. code-block:: python

         >>> from icupy import icu
         >>> options = (
         ...     icu.DisplayOptions.builder()
         ...     .set_grammatical_case(icu.UDISPOPT_GRAMMATICAL_CASE_DATIVE)
         ...     .set_plural_category(icu.UDISPOPT_PLURAL_CATEGORY_FEW)
         ...     .build()
         ... )
      )doc");

  //
  // class icu::DisplayOptions::Builder
  //
  py::class_<DisplayOptions::Builder> bld(ops, "Builder", R"doc(
      Builder for :class:`DisplayOptions`.

      .. seealso::

         :meth:`DisplayOptions.builder`
      )doc");

  bld.def("build", &DisplayOptions::Builder::build, R"doc(
      Create a :class:`DisplayOptions` instance from the values configured by
      the setters.
      )doc");

  bld.def("set_capitalization", &DisplayOptions::Builder::setCapitalization,
          py::arg("capitalization"), R"doc(
      Set the capitalization option to the builder and return the builder
      itself.
      )doc");

  bld.def("set_display_length", &DisplayOptions::Builder::setDisplayLength,
          py::arg("display_length"), R"doc(
      Set the display length option to the builder and return the builder
      itself.
      )doc");

  bld.def("set_grammatical_case", &DisplayOptions::Builder::setGrammaticalCase,
          py::arg("grammatical_case"), R"doc(
      Set the grammatical case option to the builder and return the builder
      itself.
      )doc");

  bld.def("set_name_style", &DisplayOptions::Builder::setNameStyle,
          py::arg("name_style"), R"doc(
      Set the dialect handling option to the builder and return the builder
      itself.
      )doc");

  bld.def("set_noun_class", &DisplayOptions::Builder::setNounClass,
          py::arg("noun_class"), R"doc(
      Set the noun class option to the builder and return the builder itself.
      )doc");

  bld.def("set_plural_category", &DisplayOptions::Builder::setPluralCategory,
          py::arg("plural_category"), R"doc(
      Set the plural category option to the builder and return the builder
      itself.
      )doc");

  bld.def("set_substitute_handling",
          &DisplayOptions::Builder::setSubstituteHandling,
          py::arg("substitute_handling"), R"doc(
      Set the substitute handling option to the builder and return the builder
      itself.
      )doc");

  //
  // class icu::DisplayOptions
  //
  ops.def(py::init<const DisplayOptions &>(), py::arg("other"), R"doc(
      Initialize a :class:`!DisplayOptions` instance from a copy of *other*.
      )doc");

  ops.def_static("builder", &DisplayOptions::builder, R"doc(
      Create a builder with the UNDEFINED values for all parameters.
      )doc");

  ops.def("copy_to_builder", &DisplayOptions::copyToBuilder, R"doc(
      Create a builder with the same values from this instance.
      )doc");

  ops.def("get_capitalization", &DisplayOptions::getCapitalization, R"doc(
      Return the capitalization option.
      )doc");

  ops.def("get_display_length", &DisplayOptions::getDisplayLength, R"doc(
      Return the display length option.
      )doc");

  ops.def("get_grammatical_case", &DisplayOptions::getGrammaticalCase, R"doc(
      Return the grammatical case option.
      )doc");

  ops.def("get_name_style", &DisplayOptions::getNameStyle, R"doc(
      Return the dialect handling option.
      )doc");

  ops.def("get_noun_class", &DisplayOptions::getNounClass, R"doc(
      Return the noun class option.
      )doc");

  ops.def("get_plural_category", &DisplayOptions::getPluralCategory, R"doc(
      Return the plural category option.
      )doc");

  ops.def("get_substitute_handling", &DisplayOptions::getSubstituteHandling,
          R"doc(
      Return the substitute handling option.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 72)
}
