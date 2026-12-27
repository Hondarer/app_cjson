# packages

このディレクトリには、[cJSON の Releases ページ](https://github.com/DaveGamble/cJSON/releases) から取得した cJSON のリリース アーカイブ (zip) を配置します。

- ファイル名の例: `cJSON-1.7.19.zip` (バージョン番号をファイル名に含めること)
- 常に 1 個のみを配置する運用とします。バージョン更新時は、古いアーカイブを削除し、新しいアーカイブに置き換えてください。
- `make` 実行時、`app/cjson/bin_internal/extract_package.py` がここに配置された zip を自動検出し、`prod/include/`, `prod/libsrc/cjson/` へ展開します。
- 万一複数のアーカイブが存在する場合はエラーにはせず、ファイル名のバージョン番号が最も新しいものを自動的に採用し、未採用のアーカイブを削除するよう警告を表示します。

## 配置しているアーカイブ

- 取得元: <https://github.com/DaveGamble/cJSON/archive/refs/tags/v1.7.19.zip>
- バージョン: 1.7.19
- SHA-256: `83fb7750db0601dca735868b8fb1da1318da2d2a1331a9a7da923cb891d26ea9`
- ライセンス: アーカイブ内の `LICENSE` (MIT License)

```sh
sha256sum app/cjson/packages/cJSON-1.7.19.zip
```

配布元はハッシュを公開していません。GitHub から取得し直したアーカイブと、SHA-256 を比べます。  
バージョンを更新するときは、この節のバージョンとハッシュ、ワークスペースの部品の一覧 (`app/c-modernization-kit/external-components.toml`) も同じ内容に更新します。

取得方法や配置手順の詳細は [../README.md](../README.md) を参照してください。
