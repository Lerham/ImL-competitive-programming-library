# Sourceリンクの検査

全てのGit管理下の `.cpp`（テスト用も含む）の1行目に、このリポジトリの該当ファイルを指す固定コミットURLを書く。

```
// Source: https://github.com/Lerham/ImL-competitive-programming-library/blob/<40文字のコミットSHA>/<ファイルパス>
```

コードを書き換えた場合は、コード変更を先にコミットし、そのコミットのSHAを使って1行目を更新してから、Source更新もコミットする。2つをまとめてpushすれば中間状態でCIが失敗しない。パスの空白などはURLエンコードする。

リポジトリのルートで次を実行する。浅いcloneの場合は先に `git fetch --unshallow` を実行する。

```sh
python3 scripts/check_source_links.py
python3 -m unittest discover -s scripts -p 'test_source_links.py'
```

検査は参照コミットがHEADの祖先であること、パスが一致すること、Sourceの先頭1行を除く本文が同じであることを確認する（CRLF/LFのみ許容）。GitHub Actions でも実行する。コンテスト開始前に公開されていたかはこの検査では保証しない。
