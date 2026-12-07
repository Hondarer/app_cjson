#include <testfw.h>

#include <cJSON.h>
#include <cJSON_PatchCheck.h>
#include <cJSON_Utils.h>

class cjsonIntegrationTest : public Test
{
};

// JSON のパース結果が元の値と一致することの確認
TEST_F(cjsonIntegrationTest, parse_and_print_roundtrip)
{
    // Arrange
    // [状態] - name が "cjson"、version が 1 の JSON 文字列を用意する。
    const char *input = "{\"name\":\"cjson\",\"version\":1}";

    // Pre-Assert

    // Act
    // [手順] - JSON 文字列 input を指定して cjson_app_cJSON_Parse() を呼び出す。
    cJSON *root = cjson_app_cJSON_Parse(input);

    // Assert
    ASSERT_NE(nullptr, root); // [確認_正常系] - cjson_app_cJSON_Parse() の戻り値が nullptr 以外であること。
    cJSON *name = cjson_app_cJSON_GetObjectItemCaseSensitive(root, "name");
    ASSERT_NE(
        nullptr,
        name); // [確認_正常系] - "name" を取得した cjson_app_cJSON_GetObjectItemCaseSensitive() の戻り値が nullptr 以外であること。
    EXPECT_STREQ("cjson",
                 cjson_app_cJSON_GetStringValue(
                     name)); // [確認_正常系] - cjson_app_cJSON_GetStringValue() の戻り値が "cjson" であること。
    cJSON *version = cjson_app_cJSON_GetObjectItemCaseSensitive(root, "version");
    ASSERT_NE(
        nullptr,
        version); // [確認_正常系] - "version" を取得した cjson_app_cJSON_GetObjectItemCaseSensitive() の戻り値が nullptr 以外であること。
    EXPECT_EQ(1, version->valueint); // [確認_正常系] - version->valueint が 1 であること。

    // Cleanup
    cjson_app_cJSON_Delete(root);
}

// 不正な JSON のパースが NULL を返すことの確認
TEST_F(cjsonIntegrationTest, parse_invalid_json_returns_null)
{
    // Arrange
    const char *input = "{invalid"; // [状態] - 不正な JSON 文字列 "{invalid" を用意する。

    // Pre-Assert

    // Act
    // [手順] - 不正な JSON 文字列 input を指定して cjson_app_cJSON_Parse() を呼び出す。
    cJSON *root = cjson_app_cJSON_Parse(input);

    // Assert
    EXPECT_EQ(nullptr, root); // [確認_異常系] - cjson_app_cJSON_Parse() の戻り値が nullptr であること。
}

// MergePatch が patch を適用することの確認
TEST_F(cjsonIntegrationTest, utils_merge_patch_applies_patch)
{
    // Arrange
    // [状態] - name が "cjson"、version が 1 の target を用意する。
    cJSON *target = cjson_app_cJSON_Parse("{\"name\":\"cjson\",\"version\":1}");
    cJSON *patch = cjson_app_cJSON_Parse("{\"version\":2}"); // [状態] - version が 2 の patch を用意する。

    // Pre-Assert

    // Act
    // [手順] - RFC 7396 準拠のマージとして、target と patch を指定して cjson_app_cJSONUtils_MergePatch() を呼び出す。
    cJSON *merged = cjson_app_cJSONUtils_MergePatch(target, patch);

    // Assert
    ASSERT_NE(nullptr, merged); // [確認_正常系] - cjson_app_cJSONUtils_MergePatch() の戻り値が nullptr 以外であること。
    cJSON *version = cjson_app_cJSON_GetObjectItemCaseSensitive(merged, "version");
    ASSERT_NE(
        nullptr,
        version); // [確認_正常系] - マージ後に "version" を取得した cjson_app_cJSON_GetObjectItemCaseSensitive() の戻り値が nullptr 以外であること。
    EXPECT_EQ(2, version->valueint); // [確認_正常系] - version->valueint が 2 であること。

    // Cleanup
    cjson_app_cJSON_Delete(merged);
    cjson_app_cJSON_Delete(patch);
}
