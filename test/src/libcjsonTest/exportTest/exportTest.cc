#include <testfw.h>

#include <cJSON.h>
#include <cJSON_Integer.h>
#include <cJSON_JSONC.h>
#include <cJSON_Utils.h>

#include <set>
#include <string>
#include <type_traits>

#define MOCK_CJSON_RET(return_type, original_name, api_name, real_parameters, real_arguments, mock_parameters, \
                       mock_arguments, matchers) \
    using expected_##original_name##_fn = return_type(CJSON_STDCALL *) real_parameters; \
    static_assert(std::is_same<decltype(&api_name), expected_##original_name##_fn>::value, \
                  #api_name " のシグネチャが不一致です");
#define MOCK_CJSON_VOID(return_type, original_name, api_name, real_parameters, real_arguments, mock_parameters, \
                        mock_arguments, matchers) \
    using expected_##original_name##_fn = return_type(CJSON_STDCALL *) real_parameters; \
    static_assert(std::is_same<decltype(&api_name), expected_##original_name##_fn>::value, \
                  #api_name " のシグネチャが不一致です");
#include <mock_cjson_api_table.h>
#undef MOCK_CJSON_VOID
#undef MOCK_CJSON_RET

static const char *const kExpectedExportNames[] = {
#define MOCK_CJSON_RET(return_type, original_name, api_name, real_parameters, real_arguments, mock_parameters, \
                       mock_arguments, matchers) \
    #api_name,
#define MOCK_CJSON_VOID(return_type, original_name, api_name, real_parameters, real_arguments, mock_parameters, \
                        mock_arguments, matchers) \
    #api_name,
#include <mock_cjson_api_table.h>
#undef MOCK_CJSON_VOID
#undef MOCK_CJSON_RET
};

// libcjson_app の期待シンボルと実ライブラリの全エクスポートが一致することの確認
TEST(exportTest, cjson_symbols_match_api_table)
{
    // Arrange
    // [状態] - mock_cjson の API 表から期待する公開関数名を構築する。
    std::set<std::string> expected(std::begin(kExpectedExportNames), std::end(kExpectedExportNames));
#if defined(PLATFORM_WINDOWS)
    // [状態] - IDENT manifest シンボル名を期待値へ追加する。
    expected.insert(testing::identManifestSymbolName("libcjson_app" TESTFW_SHARED_LIBRARY_EXTENSION));
#endif /* PLATFORM_WINDOWS */
    // [状態] - 検査対象を libcjson_app の動的ライブラリとする。
    std::string path = findWorkspaceRoot() + "/app/cjson/prod/lib/libcjson_app" + TESTFW_SHARED_LIBRARY_EXTENSION;

    // Pre-Assert

    // Act
    // [手順] - path を指定して testing::getActualExportNames() を呼び出す。
    std::set<std::string> actual = testing::getActualExportNames(path);

    // Assert
    // [サブ手順参照 名前=testing.expectExportNamesMatch]
    testing::expectExportNamesMatch(expected,
                                    actual); // libcjson_app のエクスポートに不足や想定外がないこと。
}
