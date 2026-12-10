#include "main.hpp"
#include <pybind11/native_enum.h>
#include <pybind11/stl.h>
#include <unicode/measunit.h>
#include <unicode/strenum.h>

using namespace icu;

void init_measunit(py::module &m) {
#if (U_ICU_VERSION_MAJOR_NUM >= 69)
  //
  // enum UMeasurePrefix
  //
  py::native_enum<UMeasurePrefix>(m, "UMeasurePrefix", "enum.IntEnum", R"doc(
Enumeration for SI and binary prefixes, e.g., "kilo-", "nano-", "mebi-".

.. seealso::

   :func:`umeas_get_prefix_base`
   :func:`umeas_get_prefix_power`
      )doc")
      .value("UMEASURE_PREFIX_ONE", UMEASURE_PREFIX_ONE, R"doc(
             The absence of an SI or binary prefix.

             The integer representation of this enum value is an arbitrary
             implementation detail and should not be relied upon: use
             :func:`umeas_get_prefix_power` to obtain meaningful values.
             )doc")
      .value("UMEASURE_PREFIX_YOTTA", UMEASURE_PREFIX_YOTTA, R"doc(
             SI prefix: yotta, 10\*\*24.
             )doc")
      .value("UMEASURE_PREFIX_ZETTA", UMEASURE_PREFIX_ZETTA, R"doc(
             SI prefix: zetta, 10\*\*21.
             )doc")
      .value("UMEASURE_PREFIX_EXA", UMEASURE_PREFIX_EXA, R"doc(
             SI prefix: exa, 10\*\*18.
             )doc")
      .value("UMEASURE_PREFIX_PETA", UMEASURE_PREFIX_PETA, R"doc(
             SI prefix: peta, 10\*\*15.
             )doc")
      .value("UMEASURE_PREFIX_TERA", UMEASURE_PREFIX_TERA, R"doc(
             SI prefix: tera, 10\*\*12.
             )doc")
      .value("UMEASURE_PREFIX_GIGA", UMEASURE_PREFIX_GIGA, R"doc(
             SI prefix: giga, 10\*\*9.
             )doc")
      .value("UMEASURE_PREFIX_MEGA", UMEASURE_PREFIX_MEGA, R"doc(
             SI prefix: mega, 10\*\*6.
             )doc")
      .value("UMEASURE_PREFIX_KILO", UMEASURE_PREFIX_KILO, R"doc(
             SI prefix: kilo, 10\*\*3.
             )doc")
      .value("UMEASURE_PREFIX_HECTO", UMEASURE_PREFIX_HECTO, R"doc(
             SI prefix: hecto, 10\*\*2.
             )doc")
      .value("UMEASURE_PREFIX_DEKA", UMEASURE_PREFIX_DEKA, R"doc(
             SI prefix: deka, 10\*\*1.
             )doc")
      .value("UMEASURE_PREFIX_DECI", UMEASURE_PREFIX_DECI, R"doc(
             SI prefix: deci, 10\*\*-1.
             )doc")
      .value("UMEASURE_PREFIX_CENTI", UMEASURE_PREFIX_CENTI, R"doc(
             SI prefix: centi, 10\*\*-2.
             )doc")
      .value("UMEASURE_PREFIX_MILLI", UMEASURE_PREFIX_MILLI, R"doc(
             SI prefix: milli, 10\*\*-3.
             )doc")
      .value("UMEASURE_PREFIX_MICRO", UMEASURE_PREFIX_MICRO, R"doc(
             SI prefix: micro, 10\*\*-6.
             )doc")
      .value("UMEASURE_PREFIX_NANO", UMEASURE_PREFIX_NANO, R"doc(
             SI prefix: nano, 10\*\*-9.
             )doc")
      .value("UMEASURE_PREFIX_PICO", UMEASURE_PREFIX_PICO, R"doc(
             SI prefix: pico, 10\*\*-12.
             )doc")
      .value("UMEASURE_PREFIX_FEMTO", UMEASURE_PREFIX_FEMTO, R"doc(
             SI prefix: femto, 10\*\*-15.
             )doc")
      .value("UMEASURE_PREFIX_ATTO", UMEASURE_PREFIX_ATTO, R"doc(
             SI prefix: atto, 10\*\*-18.
             )doc")
      .value("UMEASURE_PREFIX_ZEPTO", UMEASURE_PREFIX_ZEPTO, R"doc(
             SI prefix: zepto, 10\*\*-21.
             )doc")
      .value("UMEASURE_PREFIX_YOCTO", UMEASURE_PREFIX_YOCTO, R"doc(
             SI prefix: yocto, 10\*\*-24.
             )doc")
      .value("UMEASURE_PREFIX_KIBI", UMEASURE_PREFIX_KIBI, R"doc(
             Binary prefix: kibi, 1024\*\*1.
             )doc")
      .value("UMEASURE_PREFIX_MEBI", UMEASURE_PREFIX_MEBI, R"doc(
             Binary prefix: mebi, 1024\*\*2.
             )doc")
      .value("UMEASURE_PREFIX_GIBI", UMEASURE_PREFIX_GIBI, R"doc(
             Binary prefix: gibi, 1024\*\*3.
             )doc")
      .value("UMEASURE_PREFIX_TEBI", UMEASURE_PREFIX_TEBI, R"doc(
             Binary prefix: tebi, 1024\*\*4.
             )doc")
      .value("UMEASURE_PREFIX_PEBI", UMEASURE_PREFIX_PEBI, R"doc(
             Binary prefix: pebi, 1024\*\*5.
             )doc")
      .value("UMEASURE_PREFIX_EXBI", UMEASURE_PREFIX_EXBI, R"doc(
             Binary prefix: exbi, 1024\*\*6.
             )doc")
      .value("UMEASURE_PREFIX_ZEBI", UMEASURE_PREFIX_ZEBI, R"doc(
             Binary prefix: zebi, 1024\*\*7.
             )doc")
      .value("UMEASURE_PREFIX_YOBI", UMEASURE_PREFIX_YOBI, R"doc(
             Binary prefix: yobi, 1024\*\*8.
             )doc")
      .export_values()
      .finalize();
#endif // (U_ICU_VERSION_MAJOR_NUM >= 69)

#if (U_ICU_VERSION_MAJOR_NUM >= 67)
  //
  // enum UMeasureUnitComplexity
  //
  py::native_enum<UMeasureUnitComplexity>(m, "UMeasureUnitComplexity",
                                          "enum.IntEnum", R"doc(
Enumeration for unit complexity.

There are three levels:

- SINGLE: A single unit, optionally with a power and/or SI or binary prefix.
  Examples: hectare, square-kilometer, kilojoule, per-second, mebibyte.
- COMPOUND: A unit composed of the product of multiple single units.
  Examples: meter-per-second, kilowatt-hour, kilogram-meter-per-square-second.
- MIXED: A unit composed of the sum of multiple single units. Examples:
  foot+inch, hour+minute+second, degree+arcminute+arcsecond.

The complexity determines which operations are available. For example, you
cannot set the power or prefix of a compound unit.
      )doc")
      .value("UMEASURE_UNIT_SINGLE", UMEASURE_UNIT_SINGLE, R"doc(
             A single unit, like kilojoule.
             )doc")
      .value("UMEASURE_UNIT_COMPOUND", UMEASURE_UNIT_COMPOUND, R"doc(
             A compound unit, like meter-per-second.
             )doc")
      .value("UMEASURE_UNIT_MIXED", UMEASURE_UNIT_MIXED, R"doc(
             A mixed unit, like hour+minute.
             )doc")
      .export_values()
      .finalize();
#endif // (U_ICU_VERSION_MAJOR_NUM >= 67)

  //
  // class icu::MeasureUnit
  //
  py::class_<MeasureUnit, UObject> mu(m, "MeasureUnit", R"doc(
      Unit such as length, mass, volume, currency, etc.

      A unit is coupled with a numeric amount to produce a :class:`Measure`.

      .. seealso::

         :class:`CurrencyUnit`
         :class:`TimeUnit`
      )doc");

  mu.def(py::init<const MeasureUnit &>(), py::arg("other"), R"doc(
      Initialize a :class:`!MeasureUnit` instance from a copy of *other*.
      )doc");

  mu.def("__copy__", &MeasureUnit::clone, R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  mu.def(
      "__deepcopy__",
      [](const MeasureUnit &self, py::dict & /* memo */) {
        return self.clone();
      },
      py::arg("memo"), R"doc(
      Return a copy of this object.

      This is equivalent to calling :meth:`.clone`.
      )doc");

  mu.def(
      "__eq__",
      [](const MeasureUnit &self, const UObject &other) {
        return self == other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* == *other*.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def(
      "__ne__",
      [](const MeasureUnit &self, const UObject &other) {
        return self != other;
      },
      py::is_operator(), py::arg("other"), R"doc(
      Return *self* != *other*.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

  mu.def("clone", &MeasureUnit::clone, R"doc(
      Return a copy of this object.

      .. seealso::

         :meth:`.__copy__`
         :meth:`.__deepcopy__`
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_acre",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createAcre(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: acre.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_acre_foot",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createAcreFoot(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: acre-foot.
      )doc");

  mu.def_static(
      "create_ampere",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createAmpere(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of electric: ampere.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_arc_minute",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createArcMinute(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of angle: arc-minute.
      )doc");

  mu.def_static(
      "create_arc_second",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createArcSecond(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of angle: arc-second.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_astronomical_unit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createAstronomicalUnit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: astronomical-unit.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 63)
  mu.def_static(
      "create_atmosphere",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createAtmosphere(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: atmosphere.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 63)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_bar",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBar(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: bar.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_barrel",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBarrel(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: barrel.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 73)
  mu.def_static(
      "create_beaufort",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBeaufort(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of speed: beaufort.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 73)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_becquerel",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBecquerel(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: becquerel.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_bit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: bit.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_british_thermal_unit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBritishThermalUnit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: british-thermal-unit.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_british_thermal_unit_it",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBritishThermalUnitIt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: british-thermal-unit (IT).
      )doc");

  mu.def_static(
      "create_bu_jp",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBuJp(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: bu (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_bushel",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createBushel(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: bushel.
      )doc");

  mu.def_static(
      "create_byte",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createByte(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: byte.
      )doc");

  mu.def_static(
      "create_calorie",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCalorie(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: calorie.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_calorie_it",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCalorieIt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: calorie (IT).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_candela",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCandela(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of light: candela.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_carat",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCarat(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: carat.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_celsius",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCelsius(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of temperature: celsius.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_centiliter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCentiliter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: centiliter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_centimeter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCentimeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: centimeter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_century",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCentury(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: century.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_chain",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createChain(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: chain.
      )doc");

  mu.def_static(
      "create_cho",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCho(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: cho (Japan).
      )doc");

  mu.def_static(
      "create_coulomb",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCoulomb(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of electric: coulomb.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_cubic_centimeter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCubicCentimeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cubic-centimeter.
      )doc");

  mu.def_static(
      "create_cubic_foot",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCubicFoot(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cubic-foot.
      )doc");

  mu.def_static(
      "create_cubic_inch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCubicInch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cubic-inch.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_cubic_kilometer",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCubicKilometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cubic-kilometer.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_cubic_meter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCubicMeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cubic-meter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_cubic_mile",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCubicMile(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cubic-mile.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_cubic_yard",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCubicYard(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cubic-yard.
      )doc");

  mu.def_static(
      "create_cup",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCup(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cup.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_cup_imperial",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCupImperial(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cup (imperial).
      )doc");

  mu.def_static(
      "create_cup_jp",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCupJp(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cup (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_cup_metric",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createCupMetric(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: cup (metric).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_dalton",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDalton(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: dalton.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_day",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDay(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: day.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_day_person",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDayPerson(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: day-person.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_decade",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDecade(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: decade.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_deciliter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDeciliter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: deciliter.
      )doc");

  mu.def_static(
      "create_decimeter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDecimeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: decimeter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_degree",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDegree(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of angle: degree.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_dessert_spoon",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDessertSpoon(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: dessert-spoon.
      )doc");

  mu.def_static(
      "create_dessert_spoon_imperial",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDessertSpoonImperial(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: dessert-spoon (imperial).
      )doc");

  mu.def_static(
      "create_dot",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDot(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: dot.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_dot_per_centimeter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDotPerCentimeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: dot-per-centimeter.
      )doc");

  mu.def_static(
      "create_dot_per_inch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDotPerInch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: dot-per-inch.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_dram",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDram(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: dram.
      )doc");

  mu.def_static(
      "create_drop",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDrop(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: drop.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_dunam",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDunam(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: dunam.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 79)
  mu.def_static(
      "create_dyne",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createDyne(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of force: dyne.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 79)

  mu.def_static(
      "create_earth_mass",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createEarthMass(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: earth-mass.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_earth_radius",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createEarthRadius(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: earth-radius.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_electronvolt",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createElectronvolt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: electronvolt.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_em",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createEm(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: em.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_fahrenheit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFahrenheit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of temperature: fahrenheit.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_farad",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFarad(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of electric: farad.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_fathom",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFathom(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: fathom.
      )doc");

  mu.def_static(
      "create_fluid_ounce",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFluidOunce(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: fluid-ounce.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_fluid_ounce_imperial",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFluidOunceImperial(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: fluid-ounce (imperial).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_fluid_ounce_metric",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFluidOunceMetric(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: fluid-ounce (metric).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_foodcalorie",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFoodcalorie(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: foodcalorie.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_foot",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFoot(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: foot.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_fortnight",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFortnight(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: fortnight.
      )doc");

  mu.def_static(
      "create_fun",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFun(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: fun (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_furlong",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createFurlong(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: furlong.
      )doc");

  mu.def_static(
      "create_gallon",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGallon(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: gallon.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 57)
  mu.def_static(
      "create_gallon_imperial",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGallonImperial(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: gallon (imperial).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 57)

#if (U_ICU_VERSION_MAJOR_NUM >= 74)
  mu.def_static(
      "create_gasoline_energy_density",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGasolineEnergyDensity(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: gasoline-energy-density.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 74)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_generic_temperature",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGenericTemperature(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of temperature: generic.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_gforce",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGForce(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of acceleration: g-force.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_gigabit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGigabit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: gigabit.
      )doc");

  mu.def_static(
      "create_gigabyte",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGigabyte(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: gigabyte.
      )doc");

  mu.def_static(
      "create_gigahertz",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGigahertz(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of frequency: gigahertz.
      )doc");

  mu.def_static(
      "create_gigawatt",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGigawatt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of power: gigawatt.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_grain",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGrain(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: grain.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_gram",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGram(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: gram.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_gray",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createGray(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: gray.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static(
      "create_hectare",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createHectare(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: hectare.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_hectoliter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createHectoliter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: hectoliter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_hectopascal",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createHectopascal(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: hectopascal.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_henry",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createHenry(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of electric: henry.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_hertz",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createHertz(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of frequency: hertz.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_horsepower",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createHorsepower(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of power: horsepower.
      )doc");

  mu.def_static(
      "create_hour",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createHour(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: hour.
      )doc");

  mu.def_static(
      "create_inch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createInch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: inch.
      )doc");

  mu.def_static(
      "create_inch_hg",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createInchHg(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: inch-ofhg.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 70)
  mu.def_static(
      "create_item",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createItem(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: item.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 70)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_jigger",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createJigger(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: jigger.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_jo_jp",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createJoJp(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: jo (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_joule",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createJoule(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: joule.
      )doc");

  mu.def_static(
      "create_karat",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKarat(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: karat.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_katal",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKatal(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: katal.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static(
      "create_kelvin",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKelvin(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of temperature: kelvin.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_ken",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKen(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: ken (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static(
      "create_kilobit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilobit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: kilobit.
      )doc");

  mu.def_static(
      "create_kilobyte",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilobyte(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: kilobyte.
      )doc");

  mu.def_static(
      "create_kilocalorie",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilocalorie(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: kilocalorie.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_kilogram",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilogram(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: kilogram.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_kilogram_force",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilogramForce(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of force: kilogram-force.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_kilohertz",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilohertz(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of frequency: kilohertz.
      )doc");

  mu.def_static(
      "create_kilojoule",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilojoule(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: kilojoule.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_kilometer",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: kilometer.
      )doc");

  mu.def_static(
      "create_kilometer_per_hour",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilometerPerHour(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of speed: kilometer-per-hour.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_kilopascal",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilopascal(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: kilopascal.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_kilowatt",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilowatt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of power: kilowatt.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_kilowatt_hour",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKilowattHour(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: kilowatt-hour.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 70)
  mu.def_static(
      "create_kilowatt_hour_per_100_kilometer",
      []() {
        ErrorCode error_code;
        auto result =
            MeasureUnit::createKilowattHourPer100Kilometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of force: kilowatt-hour-per-100-kilometer.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 70)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_knot",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKnot(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of speed: knot.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_koku",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKoku(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: koku (Japan).
      )doc");

  mu.def_static(
      "create_kosaji",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createKosaji(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: kosaji (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 76)
  mu.def_static(
      "create_light_speed",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createLightSpeed(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of speed: light-speed.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 76)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_light_year",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createLightYear(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: light-year.
      )doc");

  mu.def_static(
      "create_liter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createLiter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: liter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_liter_per_100_kilometers",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createLiterPer100Kilometers(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of consumption: liter-per-100-kilometer.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_liter_per_kilometer",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createLiterPerKilometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of consumption: liter-per-kilometer.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_lumen",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createLumen(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of light: lumen.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_lux",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createLux(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of light: lux.
      )doc");

  mu.def_static(
      "create_megabit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMegabit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: megabit.
      )doc");

  mu.def_static(
      "create_megabyte",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMegabyte(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: megabyte.
      )doc");

  mu.def_static(
      "create_megahertz",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMegahertz(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of frequency: megahertz.
      )doc");

  mu.def_static(
      "create_megaliter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMegaliter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: megaliter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_megapascal",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMegapascal(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: megapascal.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_megapixel",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMegapixel(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: megapixel.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_megawatt",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMegawatt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of power: megawatt.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_meter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: meter.
      )doc");

  mu.def_static(
      "create_meter_per_second",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMeterPerSecond(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of speed: meter-per-second.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_meter_per_second_squared",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMeterPerSecondSquared(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of acceleration: meter-per-square-second.
      )doc");

  mu.def_static(
      "create_metric_ton",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMetricTon(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: metric-ton

      .. version-deprecated:: ICU78

         Use :meth:`.create_tonne` instead.
      )doc");

  mu.def_static(
      "create_microgram",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMicrogram(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: microgram.
      )doc");

  mu.def_static(
      "create_micrometer",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMicrometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: micrometer.
      )doc");

  mu.def_static(
      "create_microsecond",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMicrosecond(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: microsecond.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_mile",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMile(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: mile.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_mile_per_gallon",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilePerGallon(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of consumption: mile-per-gallon.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 57)
  mu.def_static(
      "create_mile_per_gallon_imperial",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilePerGallonImperial(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of consumption: mile-per-gallon (imperial).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 57)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_mile_per_hour",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilePerHour(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of speed: mile-per-hour.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_mile_scandinavian",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMileScandinavian(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: mile (Scandinavian).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_milliampere",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilliampere(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of electric: milliampere.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_millibar",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMillibar(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: millibar.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_milligram",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilligram(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: milligram.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 69)
  mu.def_static(
      "create_milligram_ofglucose_per_deciliter",
      []() {
        ErrorCode error_code;
        auto result =
            MeasureUnit::createMilligramOfglucosePerDeciliter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: milligram-ofglucose-per-deciliter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 69)

#if (U_ICU_VERSION_MAJOR_NUM >= 57)
  mu.def_static(
      "create_milligram_per_deciliter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilligramPerDeciliter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: milligram-per-deciliter.

      .. version-deprecated:: ICU78

         Use :meth:`.create_milligram_ofglucose_per_deciliter` instead.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 57)

#if (U_ICU_VERSION_MAJOR_NUM >= 79)
  mu.def_static(
      "create_milliinch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilliinch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: milliinch.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 79)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_milliliter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilliliter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: milliliter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_millimeter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMillimeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: millimeter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_millimeter_of_mercury",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMillimeterOfMercury(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: millimeter-ofhg.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 57)
  mu.def_static(
      "create_millimole_per_liter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMillimolePerLiter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: millimole-per-liter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 57)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_millisecond",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMillisecond(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: millisecond.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_milliwatt",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMilliwatt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of power: milliwatt.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_minute",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMinute(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: minute.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_mole",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMole(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: mole.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_month",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMonth(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: month.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_month_person",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createMonthPerson(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: month-person.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_nanometer",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createNanometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: nanometer.
      )doc");

  mu.def_static(
      "create_nanosecond",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createNanosecond(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: nanosecond.
      )doc");

  mu.def_static(
      "create_nautical_mile",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createNauticalMile(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: nautical-mile.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_newton",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createNewton(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of force: newton.
      )doc");

  mu.def_static(
      "create_newton_meter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createNewtonMeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of torque: newton-meter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 76)
  mu.def_static(
      "create_night",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createNight(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: night.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 76)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_ofglucose",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createOfglucose(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: ofglucose.
      )doc");

  mu.def_static(
      "create_ofhg",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createOfhg(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: ofhg.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_ohm",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createOhm(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
  Create the unit of electric: ohm.
  )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_osaji",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createOsaji(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: osaji (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_ounce",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createOunce(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: ounce.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_ounce_troy",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createOunceTroy(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: ounce-troy.
      )doc");

  mu.def_static(
      "create_parsec",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createParsec(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: parsec.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_part",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPart(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: part.
      )doc");

  mu.def_static(
      "create_part_per_1e6",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPartPer1E6(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: part-per-1e6.
      )doc");

  mu.def_static(
      "create_part_per_1e9",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPartPer1E9(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: part-per-1e9.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 57)
  mu.def_static(
      "create_part_per_million",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPartPerMillion(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: part-per-million.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 57)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_pascal",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPascal(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: pascal.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 63)
  mu.def_static(
      "create_percent",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPercent(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: percent.

      .. seealso::

         :func:`nounit.percent <icupy.icu.nounit.percent>`
      )doc");

  mu.def_static(
      "create_permille",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPermille(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: permille.

      .. seealso::

         :func:`nounit.permille <icupy.icu.nounit.permille>`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 63)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_permyriad",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPermyriad(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: permyriad.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 63)
  mu.def_static(
      "create_petabyte",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPetabyte(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: petabyte.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 63)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_picometer",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPicometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: picometer.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_pinch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPinch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: pinch.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_pint",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPint(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: pint.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_pint_imperial",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPintImperial(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: pint (imperial).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_pint_metric",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPintMetric(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: pint (metric).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_pixel",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPixel(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: pixel.
      )doc");

  mu.def_static(
      "create_pixel_per_centimeter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPixelPerCentimeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: pixel-per-centimeter.
      )doc");

  mu.def_static(
      "create_pixel_per_inch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPixelPerInch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of graphics: pixel-per-inch.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 59)
  mu.def_static(
      "create_point",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPoint(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: point.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 59)

#if (U_ICU_VERSION_MAJOR_NUM == 77)
  mu.def_static(
      "create_portion_per_1e9",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPortionPer1E9(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of concentration: portion-per-1e9.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM == 77)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_pound",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPound(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: pound.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 79)
  mu.def_static(
      "create_poundal",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPoundal(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of force: poundal.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 79)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_pound_foot",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPoundFoot(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of torque: pound-force-foot.
      )doc");

  mu.def_static(
      "create_pound_force",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPoundForce(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of force: pound-force.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_pound_per_square_inch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createPoundPerSquareInch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of pressure: pound-force-per-square-inch.
      )doc");

  mu.def_static(
      "create_quart",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createQuart(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: quart.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 72)
  mu.def_static(
      "create_quarter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createQuarter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: quarter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 72)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static(
      "create_quart_imperial",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createQuartImperial(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: quart (imperial).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_radian",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createRadian(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of angle: radian.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_rankine",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createRankine(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of temperature: rankine.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 56)
  mu.def_static(
      "create_revolution_angle",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createRevolutionAngle(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of angle: revolution.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 56)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_ri_jp",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createRiJp(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: ri (Japan).
      )doc");

  mu.def_static(
      "create_rin",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createRin(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: rin (Japan).
      )doc");

  mu.def_static(
      "create_rod",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createRod(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: rod.
      )doc");

  mu.def_static(
      "create_sai",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSai(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: sai (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_second",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSecond(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: second.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_se_jp",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSeJp(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: se (Japan).
      )doc");

  mu.def_static(
      "create_shaku",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createShaku(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: shaku (Japan).
      )doc");

  mu.def_static(
      "create_shaku_cloth",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createShakuCloth(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: shaku-cloth (Japan).
      )doc");

  mu.def_static(
      "create_shaku_length",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createShakuLength(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: shaku-length (Japan).
      )doc");

  mu.def_static(
      "create_siemens",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSiemens(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of electric: siemens.
      )doc");

  mu.def_static(
      "create_sievert",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSievert(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: sievert.
      )doc");

  mu.def_static(
      "create_slug",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSlug(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: slug.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_solar_luminosity",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSolarLuminosity(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of light: solar-luminosity.
      )doc");

  mu.def_static(
      "create_solar_mass",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSolarMass(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: solar-mass.
      )doc");

  mu.def_static(
      "create_solar_radius",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSolarRadius(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: solar-radius.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_square_centimeter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSquareCentimeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: square-centimeter.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_square_foot",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSquareFoot(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: square-foot.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_square_inch",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSquareInch(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: square-inch.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_square_kilometer",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSquareKilometer(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: square-kilometer.
      )doc");

  mu.def_static(
      "create_square_meter",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSquareMeter(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: square-meter.
      )doc");

  mu.def_static(
      "create_square_mile",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSquareMile(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: square-mile.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_square_yard",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSquareYard(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of area: square-yard.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_steradian",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSteradian(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of angle: steradian.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static(
      "create_stone",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createStone(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: stone.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_sun",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createSun(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: sun (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static(
      "create_tablespoon",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createTablespoon(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: tablespoon.
      )doc");

  mu.def_static(
      "create_teaspoon",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createTeaspoon(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: teaspoon.
      )doc");

  mu.def_static(
      "create_terabit",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createTerabit(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: terabit.
      )doc");

  mu.def_static(
      "create_terabyte",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createTerabyte(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of digital: terabyte.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_tesla",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createTesla(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of magnetic: tesla.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static(
      "create_therm_us",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createThermUs(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of energy: therm (US).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_to_jp",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createToJp(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of volume: to (Japan).
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_ton",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createTon(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: ton.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 72)
  mu.def_static(
      "create_tonne",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createTonne(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of mass: tonne.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 72)

#if (U_ICU_VERSION_MAJOR_NUM >= 54)
  mu.def_static(
      "create_volt",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createVolt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of electric: volt.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 54)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_watt",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createWatt(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of power: watt.
      )doc");

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static(
      "create_weber",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createWeber(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of magnetic: weber.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static(
      "create_week",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createWeek(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: week.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_week_person",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createWeekPerson(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: week-person.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
      "create_yard",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createYard(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of length: yard.
      )doc");

  mu.def_static(
      "create_year",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createYear(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: year.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static(
      "create_year_person",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::createYearPerson(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Create the unit of duration: year-person.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 67)
  mu.def_static(
      "for_identifier",
      [](const std::string &identifier) {
        ErrorCode error_code;
        auto result = MeasureUnit::forIdentifier(identifier, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("identifier"), R"doc(
      Create a :class:`!MeasureUnit` instance from the CLDR core unit
      identifier defined in UTS 35.

      This method supports core unit identifiers and mixed unit identifiers.
      It validates and canonicalizes the specified identifier.

      For example:

      .. code-block:: python

         MeasureUnit.for_identifier("meter-per-second")

      .. seealso::

         :meth:`.get_identifier`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 67)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_acre", &MeasureUnit::getAcre);

  mu.def_static("get_acre_foot", &MeasureUnit::getAcreFoot);

  mu.def_static("get_ampere", &MeasureUnit::getAmpere);

  mu.def_static("get_arc_minute", &MeasureUnit::getArcMinute);

  mu.def_static("get_arc_second", &MeasureUnit::getArcSecond);

  mu.def_static("get_astronomical_unit", &MeasureUnit::getAstronomicalUnit);

  mu.def_static("get_atmosphere", &MeasureUnit::getAtmosphere);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def_static(
        "get_available",
        [](const std::string &type) {
          auto type_data = type.data();
          ErrorCode error_code;
          const auto dest_capacity =
              MeasureUnit::getAvailable(type_data, nullptr, 0, error_code);
          auto result = std::vector<MeasureUnit>(dest_capacity);
          error_code.reset();
          MeasureUnit::getAvailable(type_data, result.data(), dest_capacity,
                                    error_code);
          if (error_code.isFailure()) {
            throw icupy::ICUError(error_code);
          }
          return result;
        },
        py::arg("type"), R"doc(
      Return a list of all available measurement units of the specified type.

      .. seealso::

         :meth:`.get_available_types`
      )doc")
      .def_static(
          "get_available",
          []() {
            ErrorCode error_code;
            const auto dest_capacity =
                MeasureUnit::getAvailable(nullptr, 0, error_code);
            auto result = std::vector<MeasureUnit>(dest_capacity);
            error_code.reset();
            MeasureUnit::getAvailable(result.data(), dest_capacity, error_code);
            if (error_code.isFailure()) {
              throw icupy::ICUError(error_code);
            }
            return result;
          },
          R"doc(
      Return a list of all available measurement units.
      )doc");

  mu.def_static(
      "get_available_types",
      []() {
        ErrorCode error_code;
        auto result = MeasureUnit::getAvailableTypes(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return all available measurement types.

      .. seealso::

         :meth:`.get_available`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_bar", &MeasureUnit::getBar);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_barrel", &MeasureUnit::getBarrel);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 73)
  mu.def_static("get_beaufort", &MeasureUnit::getBeaufort);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 73)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_becquerel", &MeasureUnit::getBecquerel);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_bit", &MeasureUnit::getBit);

  mu.def_static("get_british_thermal_unit",
                &MeasureUnit::getBritishThermalUnit);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_british_thermal_unit_it",
                &MeasureUnit::getBritishThermalUnitIt);

  mu.def_static("get_bu_jp", &MeasureUnit::getBuJp);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_bushel", &MeasureUnit::getBushel);

  mu.def_static("get_byte", &MeasureUnit::getByte);

  mu.def_static("get_calorie", &MeasureUnit::getCalorie);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_calorie_it", &MeasureUnit::getCalorieIt);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_candela", &MeasureUnit::getCandela);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_carat", &MeasureUnit::getCarat);

  mu.def_static("get_celsius", &MeasureUnit::getCelsius);

  mu.def_static("get_centiliter", &MeasureUnit::getCentiliter);

  mu.def_static("get_centimeter", &MeasureUnit::getCentimeter);

  mu.def_static("get_century", &MeasureUnit::getCentury);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_chain", &MeasureUnit::getChain);

  mu.def_static("get_cho", &MeasureUnit::getCho);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 67)
  mu.def(
      "get_complexity",
      [](const MeasureUnit &self) {
        ErrorCode error_code;
        auto result = self.getComplexity(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the complexity of the unit.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 67)

#if (U_ICU_VERSION_MAJOR_NUM >= 77)
  mu.def(
      "get_constant_denominator",
      [](const MeasureUnit &self) {
        ErrorCode error_code;
        auto result = self.getConstantDenominator(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the constant denominator for the COMPOUND or SINGLE unit.

      Examples:

      - For the unit "liter-per-1000-kiloliter", the constant denominator is
        1000.
      - For the unit "liter-per-kilometer", the constant denominator is zero.

      .. note::

         Only works on COMPOUND and SINGLE units.

      .. seealso::

         :meth:`.get_complexity`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 77)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_coulomb", &MeasureUnit::getCoulomb);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_cubic_centimeter", &MeasureUnit::getCubicCentimeter);

  mu.def_static("get_cubic_foot", &MeasureUnit::getCubicFoot);

  mu.def_static("get_cubic_inch", &MeasureUnit::getCubicInch);

  mu.def_static("get_cubic_kilometer", &MeasureUnit::getCubicKilometer);

  mu.def_static("get_cubic_meter", &MeasureUnit::getCubicMeter);

  mu.def_static("get_cubic_mile", &MeasureUnit::getCubicMile);

  mu.def_static("get_cubic_yard", &MeasureUnit::getCubicYard);

  mu.def_static("get_cup", &MeasureUnit::getCup);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_cup_imperial", &MeasureUnit::getCupImperial);

  mu.def_static("get_cup_jp", &MeasureUnit::getCupJp);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_cup_metric", &MeasureUnit::getCupMetric);

  mu.def_static("get_dalton", &MeasureUnit::getDalton);

  mu.def_static("get_day", &MeasureUnit::getDay);

  mu.def_static("get_day_person", &MeasureUnit::getDayPerson);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_decade", &MeasureUnit::getDecade);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_deciliter", &MeasureUnit::getDeciliter);

  mu.def_static("get_decimeter", &MeasureUnit::getDecimeter);

  mu.def_static("get_degree", &MeasureUnit::getDegree);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_dessert_spoon", &MeasureUnit::getDessertSpoon);

  mu.def_static("get_dessert_spoon_imperial",
                &MeasureUnit::getDessertSpoonImperial);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 67)
  mu.def(
      "get_dimensionality",
      [](const MeasureUnit &self) {
        ErrorCode error_code;
        auto result = self.getDimensionality(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the dimensionality (power) of the SINGLE unit.

      For example, the unit "square-meter" is dimensionality 2.

      .. note::

         Only works on SINGLE units.

      .. seealso::

         :meth:`.get_complexity`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 67)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_dot", &MeasureUnit::getDot);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_dot_per_centimeter", &MeasureUnit::getDotPerCentimeter);

  mu.def_static("get_dot_per_inch", &MeasureUnit::getDotPerInch);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_dram", &MeasureUnit::getDram);

  mu.def_static("get_drop", &MeasureUnit::getDrop);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_dunam", &MeasureUnit::getDunam);

#if (U_ICU_VERSION_MAJOR_NUM >= 79)
  mu.def_static("get_dyne", &MeasureUnit::getDyne, R"doc(
      Create the unit of force: dyne.

      .. seealso::

         :meth:`.create_dyne`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 79)

  mu.def_static("get_earth_mass", &MeasureUnit::getEarthMass);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_earth_radius", &MeasureUnit::getEarthRadius);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_electronvolt", &MeasureUnit::getElectronvolt);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_em", &MeasureUnit::getEm);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_fahrenheit", &MeasureUnit::getFahrenheit);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_farad", &MeasureUnit::getFarad);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_fathom", &MeasureUnit::getFathom);

  mu.def_static("get_fluid_ounce", &MeasureUnit::getFluidOunce);

  mu.def_static("get_fluid_ounce_imperial",
                &MeasureUnit::getFluidOunceImperial);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_fluid_ounce_metric", &MeasureUnit::getFluidOunceMetric);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_foodcalorie", &MeasureUnit::getFoodcalorie);

  mu.def_static("get_foot", &MeasureUnit::getFoot);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_fortnight", &MeasureUnit::getFortnight);

  mu.def_static("get_fun", &MeasureUnit::getFun);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_furlong", &MeasureUnit::getFurlong);

  mu.def_static("get_gallon", &MeasureUnit::getGallon);

  mu.def_static("get_gallon_imperial", &MeasureUnit::getGallonImperial);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 74)
  mu.def_static("get_gasoline_energy_density",
                &MeasureUnit::getGasolineEnergyDensity);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 74)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_generic_temperature", &MeasureUnit::getGenericTemperature);

  mu.def_static("get_gforce", &MeasureUnit::getGForce);

  mu.def_static("get_gigabit", &MeasureUnit::getGigabit);

  mu.def_static("get_gigabyte", &MeasureUnit::getGigabyte);

  mu.def_static("get_gigahertz", &MeasureUnit::getGigahertz);

  mu.def_static("get_gigawatt", &MeasureUnit::getGigawatt);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_grain", &MeasureUnit::getGrain);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_gram", &MeasureUnit::getGram);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_gray", &MeasureUnit::getGray);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_hectare", &MeasureUnit::getHectare);

  mu.def_static("get_hectoliter", &MeasureUnit::getHectoliter);

  mu.def_static("get_hectopascal", &MeasureUnit::getHectopascal);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_henry", &MeasureUnit::getHenry);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_hertz", &MeasureUnit::getHertz);

  mu.def_static("get_horsepower", &MeasureUnit::getHorsepower);

  mu.def_static("get_hour", &MeasureUnit::getHour);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 67)
  mu.def("get_identifier", &MeasureUnit::getIdentifier, R"doc(
      Return the CLDR unit identifier defined in UTS 35 for the unit.

      .. seealso::

         :meth:`.for_identifier`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 67)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_inch", &MeasureUnit::getInch);

  mu.def_static("get_inch_hg", &MeasureUnit::getInchHg);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 70)
  mu.def_static("get_item", &MeasureUnit::getItem);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 70)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_jigger", &MeasureUnit::getJigger);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_jo_jp", &MeasureUnit::getJoJp);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_joule", &MeasureUnit::getJoule);

  mu.def_static("get_karat", &MeasureUnit::getKarat);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_katal", &MeasureUnit::getKatal);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_kelvin", &MeasureUnit::getKelvin);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_ken", &MeasureUnit::getKen);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_kilobit", &MeasureUnit::getKilobit);

  mu.def_static("get_kilobyte", &MeasureUnit::getKilobyte);

  mu.def_static("get_kilocalorie", &MeasureUnit::getKilocalorie);

  mu.def_static("get_kilogram", &MeasureUnit::getKilogram);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_kilogram_force", &MeasureUnit::getKilogramForce);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_kilohertz", &MeasureUnit::getKilohertz);

  mu.def_static("get_kilojoule", &MeasureUnit::getKilojoule);

  mu.def_static("get_kilometer", &MeasureUnit::getKilometer);

  mu.def_static("get_kilometer_per_hour", &MeasureUnit::getKilometerPerHour);

  mu.def_static("get_kilopascal", &MeasureUnit::getKilopascal);

  mu.def_static("get_kilowatt", &MeasureUnit::getKilowatt);

  mu.def_static("get_kilowatt_hour", &MeasureUnit::getKilowattHour);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 70)
  mu.def_static("get_kilowatt_hour_per_100_kilometer",
                &MeasureUnit::getKilowattHourPer100Kilometer);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 70)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_knot", &MeasureUnit::getKnot);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_koku", &MeasureUnit::getKoku);

  mu.def_static("get_kosaji", &MeasureUnit::getKosaji);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 76)
  mu.def_static("get_light_speed", &MeasureUnit::getLightSpeed);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 76)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_light_year", &MeasureUnit::getLightYear);

  mu.def_static("get_liter", &MeasureUnit::getLiter);

  mu.def_static("get_liter_per_100_kilometers",
                &MeasureUnit::getLiterPer100Kilometers);

  mu.def_static("get_liter_per_kilometer", &MeasureUnit::getLiterPerKilometer);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_lumen", &MeasureUnit::getLumen);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_lux", &MeasureUnit::getLux);

  mu.def_static("get_megabit", &MeasureUnit::getMegabit);

  mu.def_static("get_megabyte", &MeasureUnit::getMegabyte);

  mu.def_static("get_megahertz", &MeasureUnit::getMegahertz);

  mu.def_static("get_megaliter", &MeasureUnit::getMegaliter);

  mu.def_static("get_megapascal", &MeasureUnit::getMegapascal);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_megapixel", &MeasureUnit::getMegapixel);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_megawatt", &MeasureUnit::getMegawatt);

  mu.def_static("get_meter", &MeasureUnit::getMeter);

  mu.def_static("get_meter_per_second", &MeasureUnit::getMeterPerSecond);

  mu.def_static("get_meter_per_second_squared",
                &MeasureUnit::getMeterPerSecondSquared);

  mu.def_static("get_metric_ton", &MeasureUnit::getMetricTon);

  mu.def_static("get_microgram", &MeasureUnit::getMicrogram);

  mu.def_static("get_micrometer", &MeasureUnit::getMicrometer);

  mu.def_static("get_microsecond", &MeasureUnit::getMicrosecond);

  mu.def_static("get_mile", &MeasureUnit::getMile);

  mu.def_static("get_mile_per_gallon", &MeasureUnit::getMilePerGallon);

  mu.def_static("get_mile_per_gallon_imperial",
                &MeasureUnit::getMilePerGallonImperial);

  mu.def_static("get_mile_per_hour", &MeasureUnit::getMilePerHour);

  mu.def_static("get_mile_scandinavian", &MeasureUnit::getMileScandinavian);

  mu.def_static("get_milliampere", &MeasureUnit::getMilliampere);

  mu.def_static("get_millibar", &MeasureUnit::getMillibar);

  mu.def_static("get_milligram", &MeasureUnit::getMilligram);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 69)
  mu.def_static("get_milligram_ofglucose_per_deciliter",
                &MeasureUnit::getMilligramOfglucosePerDeciliter);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 69)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_milligram_per_deciliter",
                &MeasureUnit::getMilligramPerDeciliter);

#if (U_ICU_VERSION_MAJOR_NUM >= 79)
  mu.def_static("get_milliinch", &MeasureUnit::getMilliinch, R"doc(
      Create the unit of length: milliinch.

      .. seealso::

         :meth:`.create_milliinch`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 79)

  mu.def_static("get_milliliter", &MeasureUnit::getMilliliter);

  mu.def_static("get_millimeter", &MeasureUnit::getMillimeter);

  mu.def_static("get_millimeter_of_mercury",
                &MeasureUnit::getMillimeterOfMercury);

  mu.def_static("get_millimole_per_liter", &MeasureUnit::getMillimolePerLiter);

  mu.def_static("get_millisecond", &MeasureUnit::getMillisecond);

  mu.def_static("get_milliwatt", &MeasureUnit::getMilliwatt);

  mu.def_static("get_minute", &MeasureUnit::getMinute);

  mu.def_static("get_mole", &MeasureUnit::getMole);

  mu.def_static("get_month", &MeasureUnit::getMonth);

  mu.def_static("get_month_person", &MeasureUnit::getMonthPerson);

  mu.def_static("get_nanometer", &MeasureUnit::getNanometer);

  mu.def_static("get_nanosecond", &MeasureUnit::getNanosecond);

  mu.def_static("get_nautical_mile", &MeasureUnit::getNauticalMile);

  mu.def_static("get_newton", &MeasureUnit::getNewton);

  mu.def_static("get_newton_meter", &MeasureUnit::getNewtonMeter);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 76)
  mu.def_static("get_night", &MeasureUnit::getNight);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 76)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_ofglucose", &MeasureUnit::getOfglucose);

  mu.def_static("get_ofhg", &MeasureUnit::getOfhg);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_ohm", &MeasureUnit::getOhm);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_osaji", &MeasureUnit::getOsaji);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_ounce", &MeasureUnit::getOunce);

  mu.def_static("get_ounce_troy", &MeasureUnit::getOunceTroy);

  mu.def_static("get_parsec", &MeasureUnit::getParsec);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_part", &MeasureUnit::getPart);

  mu.def_static("get_part_per_1e6", &MeasureUnit::getPartPer1E6);

  mu.def_static("get_part_per_1e9", &MeasureUnit::getPartPer1E9);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_part_per_million", &MeasureUnit::getPartPerMillion);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_pascal", &MeasureUnit::getPascal);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_percent", &MeasureUnit::getPercent);

  mu.def_static("get_permille", &MeasureUnit::getPermille);

  mu.def_static("get_permyriad", &MeasureUnit::getPermyriad);

  mu.def_static("get_petabyte", &MeasureUnit::getPetabyte);

  mu.def_static("get_picometer", &MeasureUnit::getPicometer);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_pinch", &MeasureUnit::getPinch);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_pint", &MeasureUnit::getPint);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_pint_imperial", &MeasureUnit::getPintImperial);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_pint_metric", &MeasureUnit::getPintMetric);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_pixel", &MeasureUnit::getPixel);

  mu.def_static("get_pixel_per_centimeter",
                &MeasureUnit::getPixelPerCentimeter);

  mu.def_static("get_pixel_per_inch", &MeasureUnit::getPixelPerInch);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_point", &MeasureUnit::getPoint);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM == 77)
  mu.def_static("get_portion_per_1e9", &MeasureUnit::getPortionPer1E9);
#endif // (U_ICU_VERSION_MAJOR_NUM == 77)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_pound", &MeasureUnit::getPound);

#if (U_ICU_VERSION_MAJOR_NUM >= 79)
  mu.def_static("get_poundal", &MeasureUnit::getPoundal, R"doc(
      Create the unit of force: poundal.

      .. seealso::

         :meth:`.create_poundal`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 79)

  mu.def_static("get_pound_foot", &MeasureUnit::getPoundFoot);

  mu.def_static("get_pound_force", &MeasureUnit::getPoundForce);

  mu.def_static("get_pound_per_square_inch",
                &MeasureUnit::getPoundPerSquareInch);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 69)
  mu.def(
      "get_prefix",
      [](const MeasureUnit &self) {
        ErrorCode error_code;
        auto result = self.getPrefix(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the SI or binary prefix of the SINGLE unit.

      For example, if the unit prefix is "kilo", returns
      :attr:`~UMeasurePrefix.UMEASURE_PREFIX_KILO`.

      .. note::

         Only works on SINGLE units.

      .. seealso::

         :func:`umeas_get_prefix_base`
         :func:`umeas_get_prefix_power`
         :meth:`.get_complexity`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 69)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_quart", &MeasureUnit::getQuart);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 72)
  mu.def_static("get_quarter", &MeasureUnit::getQuarter);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 72)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def_static("get_quart_imperial", &MeasureUnit::getQuartImperial);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_radian", &MeasureUnit::getRadian);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_rankine", &MeasureUnit::getRankine);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_revolution_angle", &MeasureUnit::getRevolutionAngle);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_ri_jp", &MeasureUnit::getRiJp);

  mu.def_static("get_rin", &MeasureUnit::getRin);

  mu.def_static("get_rod", &MeasureUnit::getRod);

  mu.def_static("get_sai", &MeasureUnit::getSai);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_second", &MeasureUnit::getSecond);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_se_jp", &MeasureUnit::getSeJp);

  mu.def_static("get_shaku", &MeasureUnit::getShaku);

  mu.def_static("get_shaku_cloth", &MeasureUnit::getShakuCloth);

  mu.def_static("get_shaku_length", &MeasureUnit::getShakuLength);

  mu.def_static("get_siemens", &MeasureUnit::getSiemens);

  mu.def_static("get_sievert", &MeasureUnit::getSievert);

  mu.def_static("get_slug", &MeasureUnit::getSlug);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_solar_luminosity", &MeasureUnit::getSolarLuminosity);

  mu.def_static("get_solar_mass", &MeasureUnit::getSolarMass);

  mu.def_static("get_solar_radius", &MeasureUnit::getSolarRadius);

  mu.def_static("get_square_centimeter", &MeasureUnit::getSquareCentimeter);

  mu.def_static("get_square_foot", &MeasureUnit::getSquareFoot);

  mu.def_static("get_square_inch", &MeasureUnit::getSquareInch);

  mu.def_static("get_square_kilometer", &MeasureUnit::getSquareKilometer);

  mu.def_static("get_square_meter", &MeasureUnit::getSquareMeter);

  mu.def_static("get_square_mile", &MeasureUnit::getSquareMile);

  mu.def_static("get_square_yard", &MeasureUnit::getSquareYard);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_steradian", &MeasureUnit::getSteradian);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_stone", &MeasureUnit::getStone);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def("get_subtype", &MeasureUnit::getSubtype, R"doc(
      Return the subtype of the unit, or an empty string if it has no subtype.

      .. seealso::

         :meth:`.get_type`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_sun", &MeasureUnit::getSun);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_tablespoon", &MeasureUnit::getTablespoon);

  mu.def_static("get_teaspoon", &MeasureUnit::getTeaspoon);

  mu.def_static("get_terabit", &MeasureUnit::getTerabit);

  mu.def_static("get_terabyte", &MeasureUnit::getTerabyte);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_tesla", &MeasureUnit::getTesla);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 65)
  mu.def_static("get_therm_us", &MeasureUnit::getThermUs);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 65)

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_to_jp", &MeasureUnit::getToJp);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_ton", &MeasureUnit::getTon);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 72)
  mu.def_static("get_tonne", &MeasureUnit::getTonne);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 72)

#if (U_ICU_VERSION_MAJOR_NUM >= 53)
  mu.def("get_type", &MeasureUnit::getType, R"doc(
      Return the type of the unit, or an empty string if it has no type.

      .. seealso::

         :meth:`.get_subtype`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 53)

#if (U_ICU_VERSION_MAJOR_NUM >= 64)
  mu.def_static("get_volt", &MeasureUnit::getVolt);

  mu.def_static("get_watt", &MeasureUnit::getWatt);

#if (U_ICU_VERSION_MAJOR_NUM >= 78)
  mu.def_static("get_weber", &MeasureUnit::getWeber);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 78)

  mu.def_static("get_week", &MeasureUnit::getWeek);

  mu.def_static("get_week_person", &MeasureUnit::getWeekPerson);

  mu.def_static("get_yard", &MeasureUnit::getYard);

  mu.def_static("get_year", &MeasureUnit::getYear);

  mu.def_static("get_year_person", &MeasureUnit::getYearPerson);
#endif // (U_ICU_VERSION_MAJOR_NUM >= 64)

#if (U_ICU_VERSION_MAJOR_NUM >= 67)
  mu.def(
      "product",
      [](const MeasureUnit &self, const MeasureUnit &other) {
        ErrorCode error_code;
        auto result = self.product(other, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("other"), R"doc(
      Return the product of this unit and another unit.

      For example, multiplying "kilowatt" by "hour-per-day" returns the unit
      "kilowatt-hour-per-day".

      .. note::

         Only works on SINGLE and COMPOUND units.

      .. seealso::

         :meth:`.get_complexity`
      )doc");

  mu.def(
      "reciprocal",
      [](const MeasureUnit &self) {
        ErrorCode error_code;
        auto result = self.reciprocal(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      R"doc(
      Return the reciprocal of this unit (with the numerator and denominator
      flipped).

      For example, the reciprocal of "meter-per-second" is
      "second-per-meter".

      .. note::

         Only works on SINGLE and COMPOUND units.

      .. seealso::

         :meth:`.get_complexity`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 67)

#if (U_ICU_VERSION_MAJOR_NUM >= 68)
  mu.def(
      "split_to_single_units",
      [](const MeasureUnit &self) {
        ErrorCode error_code;
        auto pair = self.splitToSingleUnits(error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        std::vector<MeasureUnit> result(pair.second);
        for (int32_t i = 0; i < pair.second; ++i) {
          result[i] = pair.first[i];
        }
        return result;
      },
      R"doc(
      Return a list of SINGLE units contained in a MIXED or COMPOUND unit.

      Examples:

      - For the unit "meter-kilogram-per-second", returns three units:
        "meter", "kilogram", and "per-second".
      - For the unit "hour-minute-second", returns three units:
        "hour", "minute", and "second".

      .. note::

         Only works on MIXED and COMPOUND units.

      .. note::

         For units with a constant denominator, the returned single units will
         not include the constant denominator.
         To obtain the constant denominator, retrieve it from the original
         unit.

      .. seealso::

         :meth:`.get_complexity`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 68)

#if (U_ICU_VERSION_MAJOR_NUM >= 77)
  mu.def(
      "with_constant_denominator",
      [](const MeasureUnit &self, uint64_t denominator) {
        ErrorCode error_code;
        auto result = self.withConstantDenominator(denominator, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("denominator"), R"doc(
      Create a new :class:`!MeasureUnit` with the specified constant
      denominator.

      If *denominator* is 0, the constant denominator is removed from the
      returned unit.

      .. note::

         Only works on COMPOUND and SINGLE units.

      .. seealso::

         :meth:`.get_complexity`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 77)

#if (U_ICU_VERSION_MAJOR_NUM >= 67)
  mu.def(
      "with_dimensionality",
      [](const MeasureUnit &self, int32_t dimensionality) {
        ErrorCode error_code;
        auto result = self.withDimensionality(dimensionality, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("dimensionality"), R"doc(
      Create a new :class:`!MeasureUnit` with the specified dimensionality
      (power).

      For example, if *dimensionality* is 2, the returned unit will be squared.

      .. note::

         Only works on SINGLE units.

      .. note::

         If the base unit is dimensionless, :meth:`!with_dimensionality` does
         nothing.

      .. seealso::

         :meth:`.get_complexity`
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 67)

#if (U_ICU_VERSION_MAJOR_NUM >= 69)
  mu.def(
      "with_prefix",
      [](const MeasureUnit &self, UMeasurePrefix prefix) {
        ErrorCode error_code;
        auto result = self.withPrefix(prefix, error_code);
        if (error_code.isFailure()) {
          throw icupy::ICUError(error_code);
        }
        return result;
      },
      py::arg("prefix"), R"doc(
      Create a new :class:`!MeasureUnit` with the specified unit prefix.

      .. note::

         Only works on SINGLE units.

      .. seealso::

         :meth:`.get_complexity`
      )doc");

  //
  // Functions
  //
  m.def("umeas_get_prefix_base", &umeas_getPrefixBase, py::arg("unit_prefix"),
        R"doc(
      Return the base of the coefficient associated with the specified unit
      prefix.

      For example, the base is 10 for SI prefixes (kilo, micro) and 1024 for
      binary prefixes (kibi, mebi).
      )doc");

  m.def("umeas_get_prefix_power", &umeas_getPrefixPower, py::arg("unit_prefix"),
        R"doc(
      Return the exponent of the factor associated with the specified unit
      prefix.

      For example, 3 for kilo, -6 for micro, 1 for kibi, 2 for mebi, 3 for
      gibi.
      )doc");
#endif // (U_ICU_VERSION_MAJOR_NUM >= 69)
}
