#include <testfw.h>

#include <cJSON.h>
#include <cJSON_PatchCheck.h>
#include <cJSON_Integer.h>
#include <cJSON_Utils.h>

#include <cstdint>

class cjsonIntegerIntegrationTest : public Test
{
};

namespace
{

// パースした JSON を無整形で出力し、std::string で返す補助関数。
std::string parseAndPrint(const char *input)
{
    cJSON *root = cjson_app_cJSON_Parse(input);
    if (root == nullptr)
    {
        return std::string("<parse failed>");
    }
    char *text = cjson_app_cJSON_PrintUnformatted(root);
    std::string result = (text != nullptr) ? std::string(text) : std::string("<print failed>");
    cjson_app_cJSON_free(text);
    cjson_app_cJSON_Delete(root);
    return result;
}

// 項目を無整形で出力し、std::string で返す補助関数。項目は解放する。
std::string printAndDelete(cJSON *item)
{
    if (item == nullptr)
    {
        return std::string("<null item>");
    }
    char *text = cjson_app_cJSON_PrintUnformatted(item);
    std::string result = (text != nullptr) ? std::string(text) : std::string("<print failed>");
    cjson_app_cJSON_free(text);
    cjson_app_cJSON_Delete(item);
    return result;
}

} // namespace

// double では表現できない整数がパースと出力を往復しても壊れないことの確認
TEST_F(cjsonIntegerIntegrationTest, roundtrip_keeps_integers_beyond_double_precision)
{
    // Arrange
    const char *input = "[9007199254740993,-9223372036854775808,9223372036854775807,18446744073709551615]";
    // [状態] - 2^53+1、INT64_MIN、INT64_MAX、UINT64_MAX を含む JSON 配列を用意する。

    // Pre-Assert

    // Act
    std::string output = parseAndPrint(input); // [手順] - JSON 文字列 input を指定して parseAndPrint() を呼び出す。

    // Assert
    EXPECT_EQ(std::string(input),
              output); // [確認_正常系] - parseAndPrint() の戻り値が std::string(input) と一致すること。
}

// 小数と指数を含む数値が従来の double 経路のまま扱われることの確認
TEST_F(cjsonIntegerIntegrationTest, fraction_and_exponent_keep_double_path)
{
    // Arrange
    const char *input = "[1.5,1e3,-2.25]"; // [状態] - 小数と指数を含む JSON 配列を用意する。

    // Pre-Assert

    // Act
    std::string output = parseAndPrint(input); // [手順] - JSON 文字列 input を指定して parseAndPrint() を呼び出す。

    // Assert
    EXPECT_EQ(std::string("[1.5,1000,-2.25]"), output);
    // [確認_正常系] - parseAndPrint() の戻り値が "[1.5,1000,-2.25]" であること。
}

// 先頭のゼロと負のゼロが正規化されることの確認
TEST_F(cjsonIntegerIntegrationTest, normalizes_leading_zero_and_negative_zero)
{
    // Arrange
    const char *input = "[007,-0]"; // [状態] - 先頭ゼロと負のゼロを含む JSON 配列を用意する。

    // Pre-Assert

    // Act
    std::string output = parseAndPrint(input); // [手順] - JSON 文字列 input を指定して parseAndPrint() を呼び出す。

    // Assert
    EXPECT_EQ(std::string("[7,0]"), output); // [確認_正常系] - parseAndPrint() の戻り値が "[7,0]" であること。
}

// 8 種類の生成関数が期待する表記を出力することの確認
TEST_F(cjsonIntegerIntegrationTest, create_functions_emit_expected_text)
{
    // Arrange

    // Pre-Assert

    // Act
    // [手順] - 各生成関数で作成した項目を指定して printAndDelete() を呼び出す。

    // Assert
    EXPECT_EQ(std::string("-128"), printAndDelete(cjson_app_cJSON_CreateInt8(INT8_MIN)));
    // [確認_正常系] - INT8_MIN の項目に対する printAndDelete() の戻り値が "-128" であること。
    EXPECT_EQ(std::string("255"), printAndDelete(cjson_app_cJSON_CreateUInt8(UINT8_MAX)));
    // [確認_正常系] - UINT8_MAX の項目に対する printAndDelete() の戻り値が "255" であること。
    EXPECT_EQ(std::string("-32768"), printAndDelete(cjson_app_cJSON_CreateInt16(INT16_MIN)));
    // [確認_正常系] - INT16_MIN の項目に対する printAndDelete() の戻り値が "-32768" であること。
    EXPECT_EQ(std::string("65535"), printAndDelete(cjson_app_cJSON_CreateUInt16(UINT16_MAX)));
    // [確認_正常系] - UINT16_MAX の項目に対する printAndDelete() の戻り値が "65535" であること。
    EXPECT_EQ(std::string("-2147483648"), printAndDelete(cjson_app_cJSON_CreateInt32(INT32_MIN)));
    // [確認_正常系] - INT32_MIN の項目に対する printAndDelete() の戻り値が "-2147483648" であること。
    EXPECT_EQ(std::string("4294967295"), printAndDelete(cjson_app_cJSON_CreateUInt32(UINT32_MAX)));
    // [確認_正常系] - UINT32_MAX の項目に対する printAndDelete() の戻り値が "4294967295" であること。
    EXPECT_EQ(std::string("-9223372036854775808"), printAndDelete(cjson_app_cJSON_CreateInt64(INT64_MIN)));
    // [確認_正常系] - INT64_MIN の項目に対する printAndDelete() の戻り値が "-9223372036854775808" であること。
    EXPECT_EQ(std::string("18446744073709551615"), printAndDelete(cjson_app_cJSON_CreateUInt64(UINT64_MAX)));
    // [確認_正常系] - UINT64_MAX の項目に対する printAndDelete() の戻り値が "18446744073709551615" であること。
}

// 取得関数が境界値で成功し、範囲外で失敗して格納先を変えないことの確認
TEST_F(cjsonIntegerIntegrationTest, get_value_checks_range_boundaries)
{
    // Arrange
    cJSON *inRange = cjson_app_cJSON_CreateInt32(127);    // [状態] - int8_t の上限に収まる項目を用意する。
    cJSON *outOfRange = cjson_app_cJSON_CreateInt32(128); // [状態] - int8_t の上限を 1 超える項目を用意する。
    int8_t value = 42; // [状態] - 範囲外時に変更されないことを見るため 42 で初期化する。

    ASSERT_NE(nullptr,
              inRange); // [状態確認] - 127 を指定した cjson_app_cJSON_CreateInt32() の戻り値が nullptr 以外であること。
    ASSERT_NE(
        nullptr,
        outOfRange); // [状態確認] - 128 を指定した cjson_app_cJSON_CreateInt32() の戻り値が nullptr 以外であること。

    // Pre-Assert

    // Act
    // [手順] - 範囲に収まる項目 inRange を指定して cjson_app_cJSON_GetInt8Value() を呼び出す。
    cJSON_bool okInRange = cjson_app_cJSON_GetInt8Value(inRange, &value);

    // Assert
    EXPECT_TRUE(
        okInRange); // [確認_正常系] - 範囲内の値に対する cjson_app_cJSON_GetInt8Value() の戻り値が true であること。
    EXPECT_EQ(127, value); // [確認_正常系] - value が 127 であること。

    // Act_2
    // [手順] - 範囲外の項目 outOfRange を指定して cjson_app_cJSON_GetInt8Value() を呼び出す。
    cJSON_bool okOutOfRange = cjson_app_cJSON_GetInt8Value(outOfRange, &value);

    // Assert_2
    EXPECT_FALSE(
        okOutOfRange); // [確認_異常系] - 範囲外の値に対する cjson_app_cJSON_GetInt8Value() の戻り値が false であること。
    EXPECT_EQ(127, value); // [確認_異常系] - value が 127 であること。(取得失敗時に格納先が変更されないことの確認)

    // Cleanup
    cjson_app_cJSON_Delete(inRange);
    cjson_app_cJSON_Delete(outOfRange);
}

// int64_t を超える値が符号なしの取得関数でのみ得られることの確認
TEST_F(cjsonIntegerIntegrationTest, value_beyond_int64_requires_unsigned_getter)
{
    // Arrange
    cJSON *item = cjson_app_cJSON_CreateUInt64(UINT64_MAX); // [状態] - int64_t に収まらない値の項目を用意する。
    int64_t signedValue = 0;
    uint64_t unsignedValue = 0;

    ASSERT_NE(nullptr, item); // [状態確認] - cjson_app_cJSON_CreateUInt64() の戻り値が nullptr 以外であること。

    // Pre-Assert

    // Act
    // [手順] - int64_t の取得先を指定して cjson_app_cJSON_GetInt64Value() を呼び出す。
    cJSON_bool okSigned = cjson_app_cJSON_GetInt64Value(item, &signedValue);
    // [手順] - uint64_t の取得先を指定して cjson_app_cJSON_GetUInt64Value() を呼び出す。
    cJSON_bool okUnsigned = cjson_app_cJSON_GetUInt64Value(item, &unsignedValue);

    // Assert
    EXPECT_FALSE(okSigned);  // [確認_異常系] - cjson_app_cJSON_GetInt64Value() の戻り値が false であること。
    EXPECT_TRUE(okUnsigned); // [確認_正常系] - cjson_app_cJSON_GetUInt64Value() の戻り値が true であること。
    EXPECT_EQ(UINT64_MAX, unsignedValue); // [確認_正常系] - unsignedValue が UINT64_MAX であること。

    // Cleanup
    cjson_app_cJSON_Delete(item);
}

// 正確な整数を保持しない通常の数値からも取得できることの確認
TEST_F(cjsonIntegerIntegrationTest, get_value_works_for_plain_number)
{
    // Arrange
    // [状態] - 従来の cjson_app_cJSON_CreateNumber() で数値項目を用意する。
    cJSON *item = cjson_app_cJSON_CreateNumber(42);
    int8_t value = 0;

    ASSERT_NE(nullptr, item); // [状態確認] - cjson_app_cJSON_CreateNumber() の戻り値が nullptr 以外であること。
    EXPECT_FALSE(cjson_app_cJSON_HasExactInteger(
        item)); // [状態確認] - cjson_app_cJSON_HasExactInteger() の戻り値が false であること。

    // Pre-Assert

    // Act
    // [手順] - int8_t の取得先を指定して cjson_app_cJSON_GetInt8Value() を呼び出す。
    cJSON_bool ok = cjson_app_cJSON_GetInt8Value(item, &value);

    // Assert
    EXPECT_TRUE(ok);      // [確認_正常系] - cjson_app_cJSON_GetInt8Value() の戻り値が true であること。
    EXPECT_EQ(42, value); // [確認_正常系] - value が 42 であること。

    // Cleanup
    cjson_app_cJSON_Delete(item);
}

// 既存フィールドの挙動が従来どおり保たれることの確認
TEST_F(cjsonIntegerIntegrationTest, legacy_fields_keep_previous_behavior)
{
    // Arrange
    cJSON *root = cjson_app_cJSON_Parse("{\"v\":9007199254740993}"); // [状態] - 2^53+1 を値に持つ JSON を用意する。

    ASSERT_NE(nullptr, root); // [状態確認] - cjson_app_cJSON_Parse() の戻り値が nullptr 以外であること。

    // Pre-Assert

    // Act
    // [手順] - "v" を指定して cjson_app_cJSON_GetObjectItemCaseSensitive() を呼び出す。
    cJSON *item = cjson_app_cJSON_GetObjectItemCaseSensitive(root, "v");

    // Assert
    ASSERT_NE(nullptr,
              item); // [確認_正常系] - cjson_app_cJSON_GetObjectItemCaseSensitive() の戻り値が nullptr 以外であること。
    EXPECT_EQ(INT_MAX, item->valueint); // [確認_正常系] - item->valueint が INT_MAX であること。
    EXPECT_DOUBLE_EQ(9007199254740992.0, item->valuedouble);
    // [確認_正常系] - item->valuedouble が 9007199254740992.0 であること。(9007199254740993 が double の精度で丸められたことの確認)
    EXPECT_DOUBLE_EQ(9007199254740992.0, cjson_app_cJSON_GetNumberValue(item));
    // [確認_正常系] - cjson_app_cJSON_GetNumberValue() の戻り値が 9007199254740992.0 であること。

    // Cleanup
    cjson_app_cJSON_Delete(root);
}

// 複製しても正確な整数が保たれることの確認
TEST_F(cjsonIntegerIntegrationTest, duplicate_keeps_exact_integer)
{
    // Arrange
    cJSON *root = cjson_app_cJSON_Parse("[9007199254740993]"); // [状態] - 2^53+1 を含む配列を用意する。

    ASSERT_NE(nullptr, root); // [状態確認] - cjson_app_cJSON_Parse() の戻り値が nullptr 以外であること。

    // Pre-Assert

    // Act
    // [手順] - 再帰的な複製を指定して cjson_app_cJSON_Duplicate() を呼び出す。
    cJSON *copy = cjson_app_cJSON_Duplicate(root, 1);

    // Assert
    ASSERT_NE(nullptr, copy); // [確認_正常系] - cjson_app_cJSON_Duplicate() の戻り値が nullptr 以外であること。
    EXPECT_EQ(std::string("[9007199254740993]"), printAndDelete(copy));
    // [確認_正常系] - 複製した項目に対する printAndDelete() の戻り値が "[9007199254740993]" であること。

    // Cleanup
    cjson_app_cJSON_Delete(root);
}

// 比較が double では区別できない 2 値を区別することの確認
TEST_F(cjsonIntegerIntegrationTest, compare_distinguishes_values_beyond_double_precision)
{
    // Arrange
    cJSON *left = cjson_app_cJSON_CreateUInt64(18446744073709551615ULL); // [状態] - UINT64_MAX の項目を用意する。
    // [状態] - その 1 つ小さい値の項目を用意する。
    cJSON *right = cjson_app_cJSON_CreateUInt64(18446744073709551614ULL);

    ASSERT_NE(
        nullptr,
        left); // [状態確認] - UINT64_MAX を指定した cjson_app_cJSON_CreateUInt64() の戻り値が nullptr 以外であること。
    ASSERT_NE(
        nullptr,
        right); // [状態確認] - UINT64_MAX より 1 小さい値を指定した cjson_app_cJSON_CreateUInt64() の戻り値が nullptr 以外であること。
    EXPECT_DOUBLE_EQ(left->valuedouble, right->valuedouble);
    // [状態確認] - right->valuedouble が left->valuedouble と一致すること。

    // Pre-Assert

    // Act
    // [手順] - 大文字小文字を区別する指定で cjson_app_cJSON_Compare() を呼び出す。
    cJSON_bool equal = cjson_app_cJSON_Compare(left, right, 1);

    // Assert
    EXPECT_FALSE(equal); // [確認_正常系] - cjson_app_cJSON_Compare() の戻り値が false であること。

    // Cleanup
    cjson_app_cJSON_Delete(left);
    cjson_app_cJSON_Delete(right);
}

// cJSON.h の cJSON_SetIntValue は valueint と valuedouble を直接書き換えるマクロであり、
// 関数側から検知できない。ここではそのマクロが行うのと同じ直接代入を行い、
// 整合性ガードが働くことを確認する。
// マクロ自体を呼ぶと、上流の定義が valueint へ double を代入するため利用側で
// -Wfloat-conversion が出る。抑止は OS ごとの書き分けが要るうえ、検証したいのは
// 「フィールドを直接書き換えた項目の扱い」であってマクロの展開形ではないため、
// 同等の代入を直接書く。

// フィールドを直接書き換えた項目が従来の double 経路へ落ちることの確認
TEST_F(cjsonIntegerIntegrationTest, direct_field_write_falls_back_to_double_path)
{
    // Arrange
    cJSON *item = cjson_app_cJSON_CreateInt64(9007199254740993LL); // [状態] - 2^53+1 を保持する項目を用意する。

    ASSERT_NE(nullptr, item); // [状態確認] - cjson_app_cJSON_CreateInt64() の戻り値が nullptr 以外であること。
    EXPECT_TRUE(cjson_app_cJSON_HasExactInteger(
        item)); // [状態確認] - 書き換え前の cjson_app_cJSON_HasExactInteger() の戻り値が true であること。

    // Pre-Assert

    // Act
    item->valuedouble = 7.0; // [手順] - cJSON_SetIntValue マクロと同じく valuedouble を直接書き換える。
    item->valueint = 7;      // [手順] - あわせて valueint も直接書き換える。

    // Assert
    EXPECT_FALSE(cjson_app_cJSON_HasExactInteger(item));
    // [確認_正常系] - 書き換え後の cjson_app_cJSON_HasExactInteger() の戻り値が false であること。
    EXPECT_EQ(std::string("7"), printAndDelete(item));
    // [確認_正常系] - 書き換え後の printAndDelete() の戻り値が "7" であること。
}

// JSON Patch による差し替え後に新しい値が出力されることの確認
TEST_F(cjsonIntegerIntegrationTest, apply_patches_replaces_exact_integer)
{
    // Arrange
    cJSON *object = cjson_app_cJSON_Parse("{\"v\":9007199254740993}"); // [状態] - 2^53+1 を値に持つ対象を用意する。
    cJSON *patches = cjson_app_cJSON_Parse("[{\"op\":\"replace\",\"path\":\"/v\",\"value\":123}]");
    // [状態] - v を 123 へ差し替える JSON Patch を用意する。

    ASSERT_NE(nullptr,
              object); // [状態確認] - 対象を解析した cjson_app_cJSON_Parse() の戻り値が nullptr 以外であること。
    ASSERT_NE(nullptr,
              patches); // [状態確認] - パッチを解析した cjson_app_cJSON_Parse() の戻り値が nullptr 以外であること。

    // Pre-Assert

    // Act
    // [手順] - JSON Patch を指定して cjson_app_cJSONUtils_ApplyPatches() を呼び出す。
    int status = cjson_app_cJSONUtils_ApplyPatches(object, patches);

    // Assert
    EXPECT_EQ(0, status); // [確認_正常系] - cjson_app_cJSONUtils_ApplyPatches() の戻り値が 0 であること。
    EXPECT_EQ(std::string("{\"v\":123}"), printAndDelete(object));
    // [確認_正常系] - パッチ適用後の printAndDelete() の戻り値が "{\"v\":123}" であること。

    // Cleanup
    cjson_app_cJSON_Delete(patches);
}
