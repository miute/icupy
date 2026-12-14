import copy

import pytest

from icupy import icu


def test_adopt_object() -> None:
    # icu::Formattable::adoptObject(UObject *objectToAdopt)
    fmt1 = icu.Formattable()

    # icu.GregorianCalendar
    calendar1 = icu.Calendar.create_instance("en")
    assert isinstance(calendar1, icu.GregorianCalendar)
    fmt1.adopt_object(calendar1)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == calendar1

    # icu.Calendar
    calendar2 = icu.Calendar.create_instance("ja_JP@calendar=japanese")
    assert not isinstance(calendar2, icu.GregorianCalendar)
    assert isinstance(calendar2, icu.Calendar)
    fmt1.adopt_object(calendar2)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == calendar2

    # icu.DateInterval
    dtintrv = icu.DateInterval(0, 1)
    fmt1.adopt_object(dtintrv)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == dtintrv

    # icu.Measure
    measure = icu.Measure(icu.Formattable(1), icu.MeasureUnit.create_meter())
    fmt1.adopt_object(measure)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == measure

    # icu.CurrencyAmount
    curramt = icu.CurrencyAmount(1, "JPY")
    fmt1.adopt_object(curramt)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == curramt

    # icu.TimeUnitAmount
    tmutamt = icu.TimeUnitAmount(1, icu.TimeUnit.UTIMEUNIT_DAY)
    fmt1.adopt_object(tmutamt)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == tmutamt

    # icu.BasicTimeZone (OlsonTimeZone)
    tz1 = icu.TimeZone.create_time_zone("JST")
    assert isinstance(tz1, icu.BasicTimeZone)
    assert not isinstance(tz1, icu.SimpleTimeZone)
    assert not isinstance(tz1, icu.RuleBasedTimeZone)
    assert not isinstance(tz1, icu.VTimeZone)
    fmt1.adopt_object(tz1)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == tz1

    # icu.SimpleTimeZone
    tz2 = icu.TimeZone.get_gmt()
    assert isinstance(tz2, icu.SimpleTimeZone)
    fmt1.adopt_object(tz2)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == tz2

    # icu.RuleBasedTimeZone
    rule = icu.InitialTimeZoneRule("STD", 0, 0)
    tz3 = icu.RuleBasedTimeZone("r1", rule)
    fmt1.adopt_object(tz3)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == tz3

    # icu.VTimeZone
    tz4 = icu.VTimeZone.create_vtime_zone_by_id("America/New_York")
    fmt1.adopt_object(tz4)
    assert fmt1.get_type() == icu.Formattable.OBJECT
    assert fmt1.get_object() == tz4


def test_api() -> None:
    fmt2 = icu.Formattable(1231027200000.0, icu.Formattable.IS_DATE)
    fmt3 = icu.Formattable(float(icu.INT32_MAX + 1))
    fmt4 = icu.Formattable(icu.INT32_MAX)
    fmt5 = icu.Formattable(icu.INT32_MAX + 1)
    fmt8 = icu.Formattable(icu.UnicodeString("1e-3"))
    array = [fmt2, fmt3, fmt4, fmt5, fmt8]
    fmt10 = icu.Formattable(array)

    # Type icu::Formattable::getType(void)
    assert fmt2.get_type() == icu.Formattable.DATE
    assert fmt3.get_type() == icu.Formattable.DOUBLE
    assert fmt4.get_type() == icu.Formattable.LONG
    assert fmt5.get_type() == icu.Formattable.INT64
    assert fmt8.get_type() == icu.Formattable.STRING
    assert fmt10.get_type() == icu.Formattable.ARRAY

    # [2]
    # const Formattable *icu::Formattable::getArray(
    #       int32_t &count,
    #       UErrorCode &status
    # )
    array2 = fmt10.get_array()
    assert isinstance(array2, list)
    assert array2 == array

    with pytest.raises(icu.ICUError) as exc_info:
        _ = fmt2.get_array()
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_FORMAT_ERROR

    # UDate icu::Formattable::getDate(UErrorCode &status)
    assert fmt2.get_date() == 1231027200000.0

    with pytest.raises(icu.ICUError) as exc_info:
        _ = fmt3.get_date()
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_FORMAT_ERROR

    # StringPiece icu::Formattable::getDecimalNumber(UErrorCode &status)
    result = fmt3.get_decimal_number()
    assert isinstance(result, str)
    assert result == "2.147483648E+9"

    with pytest.raises(icu.ICUError) as exc_info:
        _ = fmt2.get_decimal_number()
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_STATE_ERROR

    # double icu::Formattable::getDouble(UErrorCode &status)
    assert fmt3.get_double() == icu.INT32_MAX + 1
    assert fmt4.get_double() == icu.INT32_MAX
    assert fmt5.get_double() == icu.INT32_MAX + 1

    with pytest.raises(icu.ICUError) as exc_info:
        _ = fmt2.get_double()
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_FORMAT_ERROR

    # int64_t icu::Formattable::getInt64(UErrorCode &status)
    assert fmt3.get_int64() == icu.INT32_MAX + 1
    assert fmt4.get_int64() == icu.INT32_MAX
    assert fmt5.get_int64() == icu.INT32_MAX + 1

    with pytest.raises(icu.ICUError) as exc_info:
        _ = fmt2.get_int64()
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_FORMAT_ERROR

    # int32_t icu::Formattable::getLong(UErrorCode &status)
    assert fmt4.get_long() == icu.INT32_MAX

    with pytest.raises(icu.ICUError) as exc_info:
        _ = fmt5.get_long()
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_FORMAT_ERROR

    # const UObject *icu::Formattable::getObject()
    assert fmt2.get_object() is None
    assert fmt3.get_object() is None
    assert fmt4.get_object() is None
    assert fmt5.get_object() is None
    assert fmt8.get_object() is None
    assert fmt10.get_object() is None

    # [1]
    # UnicodeString &icu::Formattable::getString(UErrorCode &status)
    result = fmt8.get_string()
    assert isinstance(result, icu.UnicodeString)
    assert result == "1e-3"

    # [4]
    # UnicodeString &icu::Formattable::getString(
    #       UnicodeString &result,
    #       UErrorCode &status
    # )
    result = icu.UnicodeString()
    output = fmt8.get_string(result)
    assert isinstance(output, icu.UnicodeString)
    assert id(result) == id(output)
    assert output == result == "1e-3"

    with pytest.raises(icu.ICUError) as exc_info:
        _ = fmt2.get_string()
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_FORMAT_ERROR

    # UBool icu::Formattable::isNumeric()
    assert fmt2.is_numeric() is False
    assert fmt3.is_numeric() is True
    assert fmt4.is_numeric() is True
    assert fmt5.is_numeric() is True
    assert fmt8.is_numeric() is False
    assert fmt10.is_numeric() is False

    # UBool icu::Formattable::operator!=(const Formattable &other)
    assert fmt3 != fmt4
    assert fmt3 != fmt5

    # UBool icu::Formattable::operator==(const Formattable &other)
    assert not (fmt3 == fmt4)
    assert not (fmt3 == fmt5)

    fmt1 = icu.Formattable()

    # void icu::Formattable::setArray(
    #       const Formattable *array,
    #       int32_t count
    # )
    fmt1.set_array(array)
    assert fmt1.get_type() == icu.Formattable.ARRAY
    assert fmt1.get_array() == array
    assert fmt1 == fmt10

    # void icu::Formattable::setDate(UDate d)
    fmt1.set_date(1231027200000.0)
    assert fmt1.get_type() == icu.Formattable.DATE
    assert fmt1.get_date() == 1231027200000.0
    assert fmt1 == fmt2

    # void icu::Formattable::setDecimalNumber(
    #       StringPiece numberString,
    #       UErrorCode &status
    # )
    fmt1.set_decimal_number("1e-3")
    assert fmt1.get_type() == icu.Formattable.DOUBLE
    assert fmt1.get_double() == 1e-3

    # void icu::Formattable::setDouble(double d)
    fmt1.set_double(icu.INT32_MAX + 1)
    assert fmt1.get_type() == icu.Formattable.DOUBLE
    assert fmt1.get_double() == icu.INT32_MAX + 1
    assert fmt1 == fmt3

    # void icu::Formattable::setInt64(int64_t ll)
    fmt1.set_int64(icu.INT32_MAX + 1)
    assert fmt1.get_type() == icu.Formattable.INT64
    assert fmt1.get_int64() == icu.INT32_MAX + 1
    assert fmt1 == fmt5

    # void icu::Formattable::setLong(int32_t l)
    fmt1.set_long(icu.INT32_MAX)
    assert fmt1.get_type() == icu.Formattable.LONG
    assert fmt1.get_long() == icu.INT32_MAX
    assert fmt1 == fmt4

    # void icu::Formattable::setString(const UnicodeString &stringToCopy)
    fmt1.set_string(icu.UnicodeString("1e-3"))
    assert fmt1.get_type() == icu.Formattable.STRING
    assert fmt1.get_string() == "1e-3"
    assert fmt1 == fmt8

    fmt1.set_string("1e+3")
    assert fmt1.get_type() == icu.Formattable.STRING
    assert fmt1.get_string() == "1e+3"
    assert fmt1 != fmt8


def test_clone() -> None:
    fmt2 = icu.Formattable(1231027200000.0, icu.Formattable.IS_DATE)
    fmt3 = icu.Formattable(float(icu.INT32_MAX))
    fmt4 = icu.Formattable(icu.INT32_MAX)
    fmt5 = icu.Formattable(icu.INT32_MAX + 1)
    fmt8 = icu.Formattable(icu.UnicodeString("1e-3"))
    array = [fmt2, fmt3, fmt4, fmt5, fmt8]
    fmt10 = icu.Formattable(array)

    # Formattable *icu::Formattable::clone()
    test1 = fmt10.clone()
    assert isinstance(test1, icu.Formattable)
    assert test1.get_type() == icu.Formattable.ARRAY
    assert test1.get_array() == array

    test2 = copy.copy(fmt10)
    assert test2.get_type() == icu.Formattable.ARRAY
    assert test2.get_array() == array

    test3 = copy.deepcopy(fmt10)
    assert test3.get_type() == icu.Formattable.ARRAY
    assert test3.get_array() == array


def test_formattable() -> None:
    # [1]
    # icu::Formattable::Formattable()
    fmt1 = icu.Formattable()
    assert fmt1.get_type() == icu.Formattable.LONG
    assert fmt1.get_long() == 0

    # [2]
    # icu::Formattable::Formattable(
    #       UDate d,
    #       ISDATE flag
    # )
    fmt2 = icu.Formattable(1231027200000.0, icu.Formattable.IS_DATE)
    assert fmt2.get_type() == icu.Formattable.DATE
    assert fmt2.get_date() == 1231027200000.0

    # [3]
    # icu::Formattable::Formattable(double d)
    fmt3 = icu.Formattable(0.0)
    assert fmt3.get_type() == icu.Formattable.DOUBLE
    assert fmt3.get_double() == 0

    # [4]
    # icu::Formattable::Formattable(int32_t l)
    fmt4 = icu.Formattable(icu.INT32_MAX)
    assert fmt4.get_type() == icu.Formattable.LONG
    assert fmt4.get_long() == icu.INT32_MAX

    # [5]
    # icu::Formattable::Formattable(int64_t ll)
    fmt5 = icu.Formattable(icu.INT32_MAX + 1)
    assert fmt5.get_type() == icu.Formattable.INT64
    assert fmt5.get_int64() == icu.INT32_MAX + 1

    # [7]
    # icu::Formattable::Formattable(
    #       StringPiece number,
    #       UErrorCode &status
    # )
    fmt7 = icu.Formattable("1e-3")
    assert fmt7.get_type() == icu.Formattable.DOUBLE
    assert fmt7.get_double() == 1e-3

    # [8]
    # icu::Formattable::Formattable(const UnicodeString &strToCopy)
    fmt8 = icu.Formattable(icu.UnicodeString("1e-3"))
    assert fmt8.get_type() == icu.Formattable.STRING
    assert fmt8.get_string() == "1e-3"

    # [10]
    # icu::Formattable::Formattable(
    #       const Formattable *arrayToCopy,
    #       int32_t count
    # )
    array = [fmt2, fmt3, fmt4, fmt5, fmt7, fmt8]
    fmt10 = icu.Formattable(array, len(array))
    assert fmt10.get_type() == icu.Formattable.ARRAY
    assert fmt10.get_array() == array

    fmt10a = icu.Formattable([fmt10])
    assert fmt10a.get_type() == icu.Formattable.ARRAY
    assert fmt10a.get_array() == [fmt10]
    assert fmt10a[0].get_type() == icu.Formattable.ARRAY
    assert fmt10a[0].get_array() == array

    # [11]
    # icu::Formattable::Formattable(UObject *objectToAdopt)

    # icu.GregorianCalendar
    calendar1 = icu.Calendar.create_instance("en")
    assert isinstance(calendar1, icu.GregorianCalendar)
    fmt11a = icu.Formattable(calendar1)
    assert fmt11a.get_type() == icu.Formattable.OBJECT
    assert type(fmt11a.get_object()) == type(calendar1)

    # icu.Calendar
    calendar2 = icu.Calendar.create_instance("ja_JP@calendar=japanese")
    assert not isinstance(calendar2, icu.GregorianCalendar)
    assert isinstance(calendar2, icu.Calendar)
    fmt11b = icu.Formattable(calendar2)
    assert fmt11b.get_type() == icu.Formattable.OBJECT
    assert type(fmt11b.get_object()) == type(calendar2)

    # icu.DateInterval
    dtintrv = icu.DateInterval(0, 1)
    fmt11c = icu.Formattable(dtintrv)
    assert fmt11c.get_type() == icu.Formattable.OBJECT
    assert type(fmt11c.get_object()) == type(dtintrv)

    # icu.Measure
    measure = icu.Measure(icu.Formattable(1), icu.MeasureUnit.create_meter())
    fmt11d = icu.Formattable(measure)
    assert fmt11d.get_type() == icu.Formattable.OBJECT
    assert type(fmt11d.get_object()) == type(measure)

    # icu.CurrencyAmount
    curramt = icu.CurrencyAmount(1, "JPY")
    fmt11e = icu.Formattable(curramt)
    assert fmt11e.get_type() == icu.Formattable.OBJECT
    assert type(fmt11e.get_object()) == type(curramt)

    # icu.TimeUnitAmount
    tmutamt = icu.TimeUnitAmount(1, icu.TimeUnit.UTIMEUNIT_DAY)
    fmt11f = icu.Formattable(tmutamt)
    assert fmt11f.get_type() == icu.Formattable.OBJECT
    assert type(fmt11f.get_object()) == type(tmutamt)

    # icu.BasicTimeZone (OlsonTimeZone)
    tz1 = icu.TimeZone.create_time_zone("JST")
    assert isinstance(tz1, icu.BasicTimeZone)
    assert not isinstance(tz1, icu.SimpleTimeZone)
    assert not isinstance(tz1, icu.RuleBasedTimeZone)
    assert not isinstance(tz1, icu.VTimeZone)
    fmt11m = icu.Formattable(tz1)
    assert fmt11m.get_type() == icu.Formattable.OBJECT
    assert type(fmt11m.get_object()) == type(tz1)

    # icu.SimpleTimeZone
    tz2 = icu.TimeZone.get_gmt()
    assert isinstance(tz2, icu.SimpleTimeZone)
    fmt11n = icu.Formattable(tz2)
    assert fmt11n.get_type() == icu.Formattable.OBJECT
    assert type(fmt11n.get_object()) == type(tz2)

    # icu.RuleBasedTimeZone
    rule = icu.InitialTimeZoneRule("STD", 0, 0)
    tz3 = icu.RuleBasedTimeZone("r1", rule)
    fmt11o = icu.Formattable(tz3)
    assert fmt11o.get_type() == icu.Formattable.OBJECT
    assert type(fmt11o.get_object()) == type(tz3)

    # icu.VTimeZone
    tz4 = icu.VTimeZone.create_vtime_zone_by_id("America/New_York")
    fmt11p = icu.Formattable(tz4)
    assert fmt11p.get_type() == icu.Formattable.OBJECT
    assert type(fmt11p.get_object()) == type(tz4)

    # [12]
    # icu::Formattable::Formattable(const Formattable &)
    fmt12 = icu.Formattable(fmt10)
    assert fmt12.get_type() == icu.Formattable.ARRAY
    assert fmt12.get_array() == array


def test_getitem() -> None:
    fmt2 = icu.Formattable(1231027200000.0, icu.Formattable.IS_DATE)
    fmt3 = icu.Formattable(float(icu.INT32_MAX))
    fmt4 = icu.Formattable(icu.INT32_MAX)
    fmt5 = icu.Formattable(icu.INT32_MAX + 1)
    fmt8 = icu.Formattable("1e-3")
    fmt10 = icu.Formattable([fmt2, fmt3, fmt4, fmt5, fmt8])

    # Formattable &icu::Formattable::operator[](int32_t index)
    assert fmt10[0] == fmt2
    assert fmt10[1] == fmt3
    assert fmt10[2] == fmt4
    assert fmt10[3] == fmt5
    assert fmt10[4] == fmt8
    with pytest.raises(IndexError):  # Non-standard
        _ = fmt10[5]
    assert fmt10[-1] == fmt8  # Non-standard

    with pytest.raises(icu.ICUError) as exc_info:  # Non-standard
        _ = fmt2[0]
    assert exc_info.value.args[0] == icu.UErrorCode.U_INVALID_FORMAT_ERROR

    assert fmt10[1].get_type() == icu.Formattable.DOUBLE
    fmt10[1].set_string("1e-3")
    assert fmt10[1].get_type() == icu.Formattable.STRING
    assert fmt10[1].get_string() == "1e-3"
