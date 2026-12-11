# Phase 2 実行結果

## 現行の判定（2026-11-12追加指示）

**A5未解決でも独立工程2〜6を進める方針へ更新し、製品分離・選択移植・専用ビルド・限定試験・導入禁止stagingを実施した。2A全体は未完了で、2B移行不可。前回の「未解決だから全工程停止」は今回の進行条件ではない。**

打鍵→ひらがな300ms未満は暫定目安、ライブ変換500ms程度を許容し1秒前後も評価、通常終了のみ400msまで待機を許容する。focus移動/IME切替へ終了待ちを転用しない。旧100ms/250msは参考値で、数値超過だけで全工程を止めない。以下の旧判定に優先する実装・検証結果とA1〜A7は末尾「新A5方針と独立工程の実装」を参照。

アドオンはEnabled=Falseかつfactoryが常にloadを拒否する。生成された`.so`を入力可能な製品と誤認しない。実IME/server/tool起動、ホスト導入、既存設定/個人データ変更、sudo/apt、2B以降、main統合は0。

## 前回の判定（2026-11-12、以下は履歴）

**2A工程1〜6の実施は再承認されたが、A5の安全なworker終了・キー配送契約を確立できず、安全停止。2A未完了、2Bへ移行不可。通常の工程間レビュー待ちを理由に停止したものではない。**

`feat/ubuntu-phase2a`の開始HEADは`8f39184501cadca22666ae50e9f0533e991704cb`、開始時clean。既存worktreeを継続使用した。Fcitx5の`PreventUnloadHint`によるコード保持を確認したが、350ms停止workerを所有するfixtureの破棄は340.195ms、実イベントループの最大遅れは340.208msだった。これは要求応答が100ms/250msを超えたためではなく、終了callbackがjoinでloopを止める構造の不適合である。詳細・A1〜A7・未検証事項は末尾「2A再開時の安全ゲート」を参照。

製品ソース・工程2〜6・専用stagingは変更/作成していない。新規の共有ライブラリは一時領域の負例fixtureであり、IMEアドオンの成果物ではない。IME起動・設定変更・sudo/apt・2B以降・main統合は未実施。以下の旧「最新状態」「未承認」は各実施時点の履歴で、この節を優先する。

**現行方針：ユーザー指示でA5を入力イベントループの長時間停止防止へ再設計。100ms/250msは参考値として保持する。[新設計・受入条件案](a5-async-design.md)と末尾のPoC結果はレビュー待ちで、A5合格・製品統合・工程再開は未承認。以下の旧停止条件と実測は履歴である。**

**最新状態：helperのaddon unload後までの回収責任を確認できず、今回の明示的な停止条件によりA5の隔離実装を開始しない。既存PoCの軽量CI組込みと調査記録だけを実施し、A5未達・工程1停止を維持する。詳細は末尾を参照。**

**最新状態（2026-11-11）：helper processの限定PoCは合成条件の8ケースで成功。実検証・製品統合は未実施で、A5未達・工程1停止を維持する。詳細は末尾「helper process限定PoC」を参照。**

## 最新の判定（2026-11-05）

**Phase 2Aは工程1のIPCゲートで停止、未完了・再設計レビュー待ち。A5未達。**
ユーザーは工程1〜6、A1〜A7に対する2A実行を承認したが、「IPCの応答性・安全条件を満たせない場合は停止」を指定した。[計画第5節](phase-02-plan.md)も同期ブロックを経路全体で制限できない場合の停止・再設計レビューを定めている。既存の同期client/transportを実コードで診断し、100ms設定でも故障経路の同期呼出しが250msを超えることを確認した。これを受け、工程2〜6の製品実装・stagingへ進んでいない。

これは現行同期経路の不適合という結果であり、期限付きtransportや非同期adapterによる実現が不可能だという結論ではない。A5を満たす再設計案は後述する。新アドオン・専用server/toolは未作成。2A合格、Phase 2前半合格、Phase 2全体完了のいずれにも該当しない。

## 承認範囲と基点

| 項目 | 実施・固定値 |
|---|---|
| 最新main | `git fetch origin`後の`b489fca1561bf12ff6b43205378220163d71c21c` |
| 作業ブランチ | `feat/ubuntu-phase2a`、上記mainから作成。HEADは同SHAのまま |
| 専用worktree | `/home/mizki/workdir/mozkey_forubuntu_mk/.local/ubuntu-phase2a/checkout` |
| 作業領域 | 以下、`P2=/home/mizki/workdir/mozkey_forubuntu_mk/.local/ubuntu-phase2a`、`P1=/home/mizki/workdir/mozkey_forubuntu_mk/.local/ubuntu-phase1`と表記 |
| 元作業ツリー | `adopt_ubuntu` / `dfc744b1e719528b32ba3c0337a49c242f64fba7`を保持 |
| 参照元 | fcitx/mozc固定SHA `384a85cf2f5db982e64c5c33cade66b2a5e5176c` |
| PR #231再確認 | [Linux対応](https://github.com/koyasi777/mozkey/pull/231)はopen・未マージ、head `f0867583f00f70f6e21af76219477106e8f54f66`。Fcitx5の追加は含まない。Phase 3のPOSIX/Zenz差分を移植していない |
| 許可された実施 | 調査、実装、jobs=2のビルド、限定テスト、作業領域のstaging、結果文書。全体60GiB・新規取得2GiB以内 |
| 行っていない操作 | sudo、apt操作、依存再導入、システム導入、実IME/server起動・登録、Fcitx5/Hazkey設定変更、辞書/モデル取得、Zenz起動、2B/2C/3、本家PR、commit/push/rebase/merge |

`AGENTS.md`、`PLANS.md`、Phase 2計画とPhase 1結果を確認した。作業worktree内に追加のAGENTS.mdはない。元作業ツリーの`.agents/`内にある未コミット規則は、そのディレクトリ外の本worktreeへは移植していない。

## 環境・依存・由来

Ubuntu 26.04.1 LTS / x86_64、GCC 15.2.0、Phase 1の検証済みBazelisk 1.30.0 / Bazel 9.0.2を再利用した。

| パッケージ/検出 | 結果 |
|---|---|
| libfcitx5core-dev / utils-dev / config-dev | dpkgで3件とも`5.1.19-1`、`install ok installed` |
| `pkg-config --modversion Fcitx5Core Fcitx5Utils Fcitx5Config` | すべて`5.1.19` |
| `pkg-config --cflags --libs`（上記3件） | Core/Utils/Configのincludeと`-lFcitx5Core -lFcitx5Utils -lFcitx5Config`を正常検出 |
| `pkg-config --exists Fcitx5Module` | 終了1。`Fcitx5Module.pc`と`/usr/include/Fcitx5/Module`は未提供。製品移植再開時にmodule依存の要否・承認範囲内の対応を再確認する。今回の診断ターゲットはFcitx5に依存しない |

バージョン・pkg-config引数・3つの.pcのSHA-256を`P2/logs/environment.json`へ記録した。ユーザーが手動導入した依存を再導入していない。

固定参照元のディレクトリ一覧とblob SHA、および以下2ファイルの本文をGitHub接続ツールで読み取り、`P2/logs/reference-sources.json`に保管した。**調査のみであり採用/コピー済みファイルではない。**

| 調査ファイル | 元blob SHA-1 | 確認事項 |
|---|---|---|
| [mozc_ipc_client.cc](https://github.com/fcitx/mozc/blob/384a85cf2f5db982e64c5c33cade66b2a5e5176c/src/unix/fcitx5/mozc_ipc_client.cc) | `d11f3b00253c2633b8f6954ab4dff0127ceb4411` | ClientFactoryのclientを直接呼び出す同期wrapper。独立したdeadline/取消の実装はない |
| [BUILD.bazel](https://github.com/fcitx/mozc/blob/384a85cf2f5db982e64c5c33cade66b2a5e5176c/src/unix/fcitx5/BUILD.bazel) | `2c499d373be8cdbc8d781f95ad8e93363ce7d429` | IPC/directの切替と共有ライブラリ構成。direct方式は採用しない |

外部ソース・画像・翻訳を製品へ移植していないため、採用ファイルのライセンス/THIRD_PARTY_NOTICES一覧は未作成。後続では計画に記録されたLGPLを含めファイルごとの確認が必要。新規診断コードはMozkey contributorsによるBSD-3-Clause表記を付した。

## 工程1の設計確認と限定検証

### 実コードから確認した待機・所有権の不足

| 経路 | 根拠 | ゲートへの影響 |
|---|---|---|
| 受信・送信 | `src/ipc/unix_ipc.cc`の`RecvMessage`/`SendMessage`はループごとに同じtimeoutでselectし直す。socketはblockingで生成 | 要求全体の絶対deadlineにならない。断片の到着が続くと待ちが累積。select後のblocking送信も別途制御が必要 |
| 接続 | `IPCClient::Init`は`Call(timeout)`より前にkey読取り・blocking connect・peer検証を行い最大2回試す | `set_timeout`では接続の全体時間を制限できない |
| 起動 | `src/client/server_launcher.cc`は20秒のready待ちと1秒間隔の最大20回ping、別の待機分岐を持つ | 起動準備をそのままイベント処理内へ置けない。今回は実行せず静的確認のみ |
| 再接続/版違い | `src/client/client.cc`の`CheckVersionOrRestartServerInternal`はShutdown/ForceTerminate/Wait/EnsureConnectionへ分岐 | timeoutを1回設定するだけでは複数往復・再起動全体を制限できない |
| 破棄 | `Client::~Client`がtimeoutを1秒に上書きしてDeleteSession | 呼出元で100msを設定しても、破棄の250ms復帰を保証できない |
| 強制終了 | `src/ipc/ipc.cc:TerminateServer`はserver_pathなしで接続し、key内process_idへsignalを送る。launcherのWaitは10秒設定 | Mozkey専用のpeer/実体パス/終了対象の検証を追加する必要。今回この経路を実行していない |
| key/profile | `IPCPathManager`のPOSIX key読取りは通常stream、既存profile選択は`.mozc`優先 | 専用profileと安全なファイルopenの契約を満たす修正は未実装。所有者・symlink・特殊ファイルも扱う必要 |

### 診断の分離範囲

新規`//ipc:ipc_deadline_probe`は**手動指定のtestonly診断実行ファイル**で、既定ビルド/テストへ追加していない。Linux専用とし、productionのIPC/clientをリンクして測定する。Fcitx5自体は起動・ロードしない。

- 新規作成した本人所有0700の空profileを必須にし、`SystemUtil::SetUserProfileDirectory`で注入する。HOME/XDG/TMPDIRもP2内へ向けた。
- IPC鍵は合成profile内に新規生成。ランダム鍵の抽象Unix socketをこの診断プロセスだけがlistenし、peerの実行パスは`/proc/self/exe`の実体と照合する。既存`.session.ipc`や他IMEのsocketへ接続しない。
- launcherをfakeに差し替え、実server起動を行わない。終了・wait・fatal dialogへの予期しない到達はfixtureエラーとする。入力は固定の`fixture`と合成protobufのみ。
- fake peerの作業threadはsocketの応答だけを生成する。測定対象のIPC/client呼出しは診断の主threadで同期実行する。GUI/InputContext操作はない。
- 外側runnerの20秒watchdogはこの診断子プロセスだけを対象とする。Fcitx5の250ms復帰保証の代わりとして数えない。

### コマンドとビルド結果

以下はP2のローカルrunnerで実行した内容の要約。`PATH=$P1/tools/bin:/usr/bin:/bin`、`USE_BAZEL_VERSION=$P1/downloads/bazel-9.0.2-linux-x86_64`、`BAZELISK_HOME=$P2/bazelisk-cache`、`ANDROID_NDK_HOME=''`を当該プロセスへ指定した。

```sh
# cwd: P2/checkout/src。外部依存の本体ダウンロードを禁止してキャッシュを再利用
bazelisk --output_user_root="$P2/bazel-output" --batch build \
  //ipc:ipc_deadline_probe --config release_build --jobs=2 \
  --repository_cache="$P1/repository-cache" --disk_cache="$P1/disk-cache" \
  --repository_disable_download --repo_env=PKG_CONFIG_PATH=

# 新しい本人所有0700の空ディレクトリを用意し、合成profileへ指定
profile=$(mktemp -d "$P2/tmp/gate-profile-XXXXXXXX")
HOME="$P2/home" XDG_CONFIG_HOME="$P2/config" XDG_DATA_HOME="$P2/data" \
XDG_CACHE_HOME="$P2/cache" TMPDIR="$P2/tmp" \
DBUS_SESSION_BUS_ADDRESS='' DISPLAY='' WAYLAND_DISPLAY='' \
  ./bazel-bin/ipc/ipc_deadline_probe "$profile"
```

最初のsandbox内BazelはNetworkMetricsCollectorのNullPointerExceptionで終了37。権限昇格の確認を経て同じ監視付きコマンドをsandbox外で再実行し、終了0。初回成功のBazel実時間27.325秒、1,093 actionsのうち756 disk-cache hit。fixtureの空profile検査等を確定後、再ビルドも終了0（runner経過12.904秒）。jobs=2、辞書再生成・外部依存本体取得なし。

sandbox内の診断はsocket bind不可でfixture終了1。別途権限昇格の確認を経て合成profile/fake peerだけの同一診断をsandbox外で実行し、次の測定を得た。診断の**終了2は受入ゲート未達を示す設計上の終了コード**であり、成功コードに読み替えていない。

| ケース | 条件 | 同期呼出し実測 | 結果 |
|---|---|---:|---|
| 即応 | timeout=100ms、即時応答 | 0.089372ms | 通常100ms目標以内 |
| 無応答 | timeout=100ms、peerは350ms無応答 | 100.208ms | Call=false、障害復帰250ms以内。peer終了待ちは測定外 |
| 断片応答 | timeout=100ms、60ms間隔で1 byteずつ6回、その後EOF | 360.775ms | **Call=trueで遅い応答を返し、100msの要求全体目標・250msの障害復帰とも未達** |
| client破棄 | 合成session作成後。事前set_timeout=100ms、DELETE_SESSION応答を350ms遅延 | 350.146ms | **250msの破棄/障害復帰目標未達**。destructorの1秒への上書きと整合 |

1回の決定的な故障注入で停止条件を満たしたため、閾値を変更したり再試行で良い数値を選んだりしていない。実Fcitx5のevent-loop dispatch時間、実serverの通常性能、cold start時間は未測定。この結果は、同期adapterの呼出しをイベント処理へ置いた場合に当該時間を費やす根拠であり、実IMEの測定を装うものではない。適用/commit・世代管理は未実装なので、遅いprotobuf応答から実入力へ確定が起こるかは未検証。

## 再設計レビュー用の対処案

計画の「直列IPC workerとFcitx5への完了通知」を具体化する候補は次のとおり。**提案段階であり、今回の停止後に製品実装していない。**

1. Fcitx5側は要求番号・InputContextのwatch参照/UUID・epoch・session世代を持つレコードを発行する。Clientは直列workerだけが所有し、UIから同時アクセスしない。起動/再接続待ちの間は準備状態を表示して新規キーをpass-throughする。
2. workerへ移すだけでは破棄時joinやkey読取りの永久待ちは残る。専用transportにCLOCK_MONOTONIC相当の絶対deadlineと取消fdを持たせ、nonblocking connect/send/recvの各pollへ**残り時間**を渡す。同一要求のsession作成・設定・retryも同じ予算に含め、受信サイズを制限する。通常要求100ms/障害復帰250msの目標は維持する。
3. profileをMozkey専用へ一括分離し、directory/key/mutexを本人所有・private権限で扱う。keyは安全なopenとfstatでsymlink・FIFO等の特殊ファイル・別所有者を拒否する。実行時探索先は`/usr/lib/mozkey`に固定し、stagingパス/PATH/他製品へfallbackしない。
4. 起動/ready待ちはUI外で有限状態として処理する。版違いはまずfail closedとし、自動的な別server終了は行わない。終了が必要な場合もpeer UID・実行パス・実peer PID・対象所有権を照合し、key内PIDだけを終了根拠にしない。addon終了は取消後に期限付きで終了できる構造にする。単なるdetachによるworker/Client放置は採用しない。
5. 完了通知はFcitx5のevent loopへ戻し、生存・focus・現在IME・epoch・要求番号が一致した応答だけを共通描画経路へ適用する。取消/切替後の応答は破棄する。結果不明のキー/commitは再送しない。通信失敗時のpreedit保持と取消/再入力UI、consumed=falseの1回だけのpass-throughを設計する。
6. 再開時は、今回の断片応答・破棄に加え、connect queue飽和、特殊keyファイル、起動失敗、版違い、全往復retry、focus out、再接続、worker/addon終了をfakeで検証する。UI dispatch時間と要求全体時間を別計測し、取消・古い応答・重複commit・他IME不干渉を検証してから工程2〜6へ進む。

## 工程・受入条件

| 工程 | 結果 |
|---|---|
| 1 依存/由来、ビルド設定とdeadline/終了契約 | 依存検出・固定参照元/PR再照合・診断ターゲットと待機/所有権調査・故障注入まで実施。製品用設定と完全な移植manifestは未作成。A5未達により停止 |
| 2 profile/名前/IPC分離と負試験 | 未実施 |
| 3 選択移植と.so/server/toolビルド | 未実施 |
| 4 callback/寿命/障害試験 | 未実施（今回のtransport故障注入だけでA4合格とはしない） |
| 5 入力/候補/周辺テキスト/専用設定 | 未実施 |
| 6 製品staging/ELF/回帰/2B実行手順 | 製品作業は未実施。今回の停止結果のみ文書化 |

| 条件 | 判定 | 証拠・残件 |
|---|---|---|
| A1 基点・由来 | 一部確認、未達 | main/参照元SHA、依存・辞書hashを確認。採用ソース/ライセンスmanifestと製品差分は未完成 |
| A2 独立性 | 未検証 | 製品ID/profile/IPC/export分離とT10負試験は未実装 |
| A3 ビルド | 未達 | 診断実行ファイルだけビルド成功。専用.so/server/tool/stagingとELF/梱包検査は未実施 |
| A4 callback | 未検証 | callback/IC/clock/候補寿命の実装・fake試験は未実施 |
| A5 IPC応答性 | **未達・停止** | 断片応答360.775ms、client破棄350.146ms。接続/launcher/終了も経路全体の制限が未実装 |
| A6 既存回帰 | 未検証 | 製品設定ON/OFF、既定package・28ケース、関連回帰は今回未実施。診断以外の実装がない段階で停止したため再ビルドしない。Phase 1成功証拠は保持 |
| A7 資産/ホスト保護 | 今回の実施範囲で合格 | 下記hash照合・予算内。ホストIME/設定への接続・変更なし |

2B/2C/3、A8〜A12、実入力、Hazkeyとの同時ロード、他OS/CI、製品の移動後実行は未実施。製品manifestと初期試験の前提がないため、実行可能な導入/staging手順は提示しない。再開後にA1〜A7を満たし、2B環境・取得/導入/起動の明示承認を受ける必要がある。

## 保護・資源予算

元作業ツリーのステージ済み5ファイルは開始/終了時のbinary diff SHA-256がともに`d2f1169c16923e8faf6706bf3500608dfe61f02727258e961a5cabe17e1e3a30`で一致。未ステージ追跡差分は両時点とも空。`.local/`を保持し、stash/reset/上書きはしていない。

Phase 1のdownloads、既存logs、展開成果物、generated配下の計76ファイルを開始/終了でSHA-256照合し、変更0。daily辞書4点は[Phase 1結果](phase-01-results.md)の記録hashと全一致、mozc.zipも`1228c8ccd9f3c7c833c61265a3c00f86ec187f721bfb8b91a8b2fcfa7c0de066`のまま。Phase 1 checkoutの追跡変更は0。bazel-output/repository-cache/disk-cacheは存続し、削除・cleanはしていない。repository/disk-cacheは診断ビルドに再利用しており、キャッシュ全ファイルの不変性までは主張しない。

記録時点のworkspace実割当は5,203,832,832 B（約4.85GiB）、60GiB以内。各ビルドは2秒間隔の容量・受信量監視付きで、全体59GiBまたは新規受信が2GiB-64MiBへ達したら子プロセス群を停止する設定、監視停止なし。新規大規模出力はP2内の作業ディスクに置いた。

全非loopback interfaceの受信カウンタ合計は906,215,370 B（約0.844GiB）で、作成以来の全受信を含めても2GiB以内。baseline記録後の増分49,035,302 Bには他アプリ通信も含む。これらはアプリ単体の厳密な取得量ではない。GitHub接続ツールによる参照元/PRの少量テキスト取得は別経路であり、`P2/logs/reference-sources.json`に保管した応答本文は2GiB予算に対し十分小さい。Bazelは外部依存本体の取得を禁止して既存cacheから成功、辞書/モデルの取得・再生成は0。

## 変更・成果物・Git状態

変更対象は5ファイルに限定した。

- `src/ipc/BUILD.bazel`：Linux専用・manual・testonlyの診断ターゲット。
- `src/ipc/ipc_deadline_probe.cc`：合成profile/fake peerを使う実transport/clientのdeadline診断。
- `docs/ubuntu/phase-02-results.md`：本書。
- `docs/ubuntu/phase-02-plan.md`：冒頭に今回の実行承認と停止状態を追記。技術契約・数値目標は変更しない。
- `PLANS.md`：今回の承認・2Aの停止/レビュー待ちを反映。

製品用の.so/server/tool/staging/archiveはない。診断成果物は`P2/checkout/src/bazel-bin/ipc/ipc_deadline_probe`、2,897,320 B、SHA-256 `4bc30ad6ea030f5506f7e0c3ade58f8438825399cbf7759443e3fc588b4a4224`。導入用成果物として扱わない。

ローカル証拠は`P2/logs/`の`baseline.json`、`reference-sources.json`、`environment.json`、`initial-gate-build*`、`gate-build*`、`ipc-deadline-probe.jsonl`/`.stderr`/`-run.json`、sandbox失敗ログ、`diagnostic-artifact.json`、`protection-check.json`。監視付きrunnerは`P2/run_gate_build.py`、診断runnerは`P2/run_gate_probe.py`。生ログ・生成profile・キャッシュ・実行ファイルはGit登録しない。

最終確認で`git diff --check`、`git diff --cached --check`、文書ローカルリンク/コマンド構文の検査を行い、上記5ファイルだけを明示してGit indexへstageした。HEADは基点のまま、commit/push先はなし。元作業ツリーの既存変更は保持。レビュー後の再開指示を待って停止する。

## A5最小修正・再測定の追記（2026-11-05）

**最新判定：既知のsocket待機と破棄の数値目標は限定試験で達成。ただしA5全体は保留、従来の未達を解除せず停止・レビュー待ち。**

ユーザーが、調査済み最小修正案の実装・限定テスト・再測定を追加承認した。対象は既存`feat/ubuntu-phase2a`、HEADは`b489fca1561bf12ff6b43205378220163d71c21c`のまま。今回はA5の期限付き同期経路のみを実装した。Worker非同期化、工程2〜6、IME/server起動・登録、ホスト設定変更、sudo/apt、2B/2C/3、commit/push/merge/rebase/PRは実施していない。以下のP1/P2は本書冒頭の作業領域を指す。

### 実装と限定範囲

既存の全利用者へtimeoutの意味変更を波及させないため、Linux専用の明示的な`Client(LinuxFcitxOptions)`と専用transportを追加した。従来constructor、Linux serverの送受信helper、Windows/macOS transport、既存launcher、serverのsession削除/回収コードは変更しない。

- `LinuxDeadline`は`std::chrono::steady_clock`を使用。外側の操作で一度だけ最大100msの期限を作り、profile/key確認、最大2回の接続試行、CREATE_SESSION、SET_REQUEST、キー/コマンド送信へ同じ期限を渡す。nested RPCごとの予算更新はしない。時計はfakeへ注入可能。
- 専用transportはnonblocking connect/send/recvと残り時間によるpollを使う。AF_UNIXのqueue-full EAGAINは有限の接続試行として失敗を返す。部分送受信・EINTR/EAGAINの再試行でも期限を更新しない。期限切れの受信内容を破棄し、request/responseは1MiB上限。wire形式は変更しない。
- profileと実行パスを必須の明示値とし、HOME/PATH/profileのfallbackを行わない。directory fdでsymlinkを拒否してprofileへ到達し、最終directory/keyの本人所有・private権限、keyの通常ファイル/サイズを検証する。keyのopenはO_NOFOLLOW/O_NONBLOCK。SO_PEERCREDのUID/PID、key内PID、`/proc/PID/exe`の実体パスを照合する。IPC prefixなどの製品ID移行は工程2のため未実施。
- Fcitx5用constructorは既存ConfigHandlerによるprofile読取りやdefault launcherの構築を行わない。通常入力から起動・ready待ち・Shutdown/ForceTerminate/Wait・fatal dialog・tool/browser起動を排除し、版違いは送信前に拒否する。通信失敗後の自動再送・履歴再生・session再生成を行わない。復旧には明示的に準備した新clientが必要であり、起動/復旧の製品フローを実装完了とはしない。
- session作成/SET_REQUESTの失敗と応答ID不一致を伝搬し、期限切れ/不正/遅いOutputは呼出元へ公開しない。失敗はfalseと空Outputで返す。実InputContextのpreedit保持・取消UIは工程4/5に属し、今回未実装・未検証。
- `CloseLinuxFcitxSession`は正常時にDELETE_SESSIONを送り、応答を確認する。終了済みフラグとローカルsessionの切離しを先に行い、明示Closeとdestructorで二重送信しない。故障時も起動/復旧せず接続込み100msで打ち切る。同じaddonのclient群には共有`LinuxFcitxCloseGroup`を渡し、一括破棄の**前にBeginCloseを呼ぶ**ことで全体を一つの100ms予算へ制限する。個別破棄を独立したgroupで繰り返しても累積上限は保証されないため、将来のaddon側でこの契約を守る必要がある。

### 限定テストと再測定

監視付きrunnerは`P2/a5-retry/run_retest.py`。jobs=2、専用HOME/XDG/TMPDIR、Phase 1の固定Bazelisk/Bazelとcacheを再利用し、`--repository_disable_download`を維持した。辞書・モデルの取得や再生成はない。

```sh
# cwd=P2/checkout/src。実IME/serverを起動せず、合成profile/fake peerだけで実行
bazelisk --output_user_root="$P2/bazel-output" --batch test \
  //ipc:linux_deadline_test //client:client_test //ipc:ipc_test \
  --config release_build --jobs=2 --test_output=errors \
  --nocache_test_results --test_timeout=60 \
  --repository_cache="$P1/repository-cache" --disk_cache="$P1/disk-cache" \
  --repository_disable_download --repo_env=PKG_CONFIG_PATH=
```

初回sandbox内のBazelは従来と同じNetworkMetricsCollectorの内部エラーで終了37。sandbox外の同一監視付き実行で再開した。初回コンパイルでは新規テストのGoogleTest namespace指定誤りがあり修正した。最終ソースでは上記コマンドが終了0、Bazel実時間25.675秒、runner経過30.323秒。既存テスト側のprotobuf戻り値未使用warningは残るが失敗はない。

| ターゲット | ケース数 | 最終結果 |
|---|---:|---|
| `//ipc:linux_deadline_test` | 21 | 全成功。fake clock、実socketのfault注入と再測定 |
| `//client:client_test` | 30 | 全成功。既存の版違い・復旧・履歴再生を含む既定動作の回帰 |
| `//ipc:ipc_test` | 1 | 成功。既定Linux transportのecho/複数接続/データサイズ試験 |
| 合計 | 52 | failure/error/disabled=0 |

新規試験では、CREATE→SET_REQUEST→KEYの累積deadline、SET_REQUEST失敗/ID不一致時の中断、失敗後の再送/履歴再生禁止、遅い有効応答/不正/過大応答の排除、版違いとpeer PID変更、正常な削除・二重Close、64clientのfake一括破棄、key symlink/FIFO/public directory拒否とsentinel不変を確認した。

| 実socket測定（接続前から計測） | 最終実測 | 判定・範囲 |
|---|---:|---|
| 正常CREATE/SET_REQUEST/KEY、20回の最大 | 0.456188ms | 通常要求100ms以内。各回の正常DELETEも確認 |
| 60ms間隔の断片応答 | 100.387934ms | 旧360.775msから改善、Call=false・出力破棄、障害250ms以内 |
| DELETE応答350ms遅延、client破棄 | 100.210135ms | 旧350.146msから改善、障害250ms以内 |
| 20client一括破棄、最初のDELETEを遅延 | 100.247953ms | 共有終了予算、累積待機を制限 |
| CREATE/SET_REQUEST/KEYを各40ms遅延 | 100.821078ms | 単一予算で最後の要求を打切り、出力非公開 |
| 無応答 | 100.244915ms | 再送なし、障害250ms以内 |
| 切断 / 不正応答 | 0.271021 / 0.202769ms | 失敗伝搬・出力破棄 |
| 1MiB送信中のbackpressure | 100.417282ms | blocking sendを回避、障害250ms以内 |
| 接続queue飽和 | 0.110547ms | 有限試行で拒否、アプリ要求送信0 |

論理予算は100msのまま。pollの丸め・スケジューリングにより故障呼出しの実復帰が100msをわずかに超える値もそのまま記録し、100ms以内だったとは扱わない。通常要求100ms・障害復帰250msの目標は変更していない。faultのdispatch値は診断呼出しから次のfake dispatch境界までであり、実Fcitx5 event loopを測定したものではない。

### A5を保留する理由と次の設計レビュー点

**socketに対するdeadlineだけで、すべての同期ブロックを取消可能にはできない。** 専用transportのdirectory/keyに対するopenat/fstat/read、およびpeer検証のreadlinkは期限の前後確認を行うが、regular filesystemやカーネル内で停止したsyscall自体を期限で中断できない。O_NONBLOCKはFIFO/通常socketの安全性には役立つが、regular fileのI/O停滞全般を100ms以内へ制限する仕組みではない。今回、その停滞の実注入・最大待機を証明する測定は行っていない。この既知の制御不能点を通常入力経路に残したまま、たまたま良い計測値を得たことだけでA5合格にしない。

また、server起動・復旧を通常入力から切り離して拒否する境界は実装したが、UI外での準備・再接続を完了させるlifecycle、実InputContextでの未確定文字列保護、addonからの共有終了group利用は未統合。実serverの通常性能・cold start・データ同期時間、実Fcitx5のdispatch、Windows/macOS実行は未検証。EINTRの処理はコードにあるがsignalによる実注入試験は未実施。

DELETE打切りでは、serverが削除済みか未実行か不確定となる場合がある。正常な削除とserver既存の回収機構は維持したが、故障時の残存sessionが即時回収される保証はない。既存watchdogの5分/60分等の回収条件と最大64sessionの制約は変更していない。Fcitx5自体が生存していると、入力欄破棄だけではプロセス死亡による回収にはならない。多数の故障時破棄で残存が蓄積する可能性は残る。

再設計候補は、検証済みendpoint/metadataを通常入力の外で準備して入力経路からfilesystem I/Oを除去し、準備中は送信しない設計と、その準備・起動/復旧の寿命/取消/所有権を定めること。Workerは代替案として残すが、今回実装していない。100ms/250msの緩和や通常入力への同期起動待ちの復活で合格扱いにせず、ここで停止する。

### 変更・証拠・保護・Git状態

今回の追加差分は9パス：`src/client/{BUILD.bazel,client.h,client.cc,linux_fcitx_client.cc}`、`src/ipc/{BUILD.bazel,linux_deadline.h,linux_deadline.cc,linux_deadline_test.cc}`、本書。新規4ファイルはLinux用実装/試験であり、Fcitx5アドオンやID/profile移行・製品梱包を作成していない。

Linux用guardを除いた既存`client.cc`がHEADと完全一致すること、`unix_ipc.cc`/`mach_ipc.cc`/`win32_ipc.cc`/`server_launcher.cc`/`session_handler.cc`/`session_watch_dog.cc`がHEADから無変更であることを確認した。非Linuxへ新しいLinux依存を要求しないBUILD分岐としたが、非Linuxのビルド/実行成功を主張しない。

開始時のステージ済み5ファイルを`P2/a5-retry/baseline/`へ保管し、Git indexも変更していない。index差分SHA-256は開始/終了とも`e1d3f87b6059ce478af6c8941eeac79e9cb4b9bb89865b9c9e2dce5294c5eacc`。今回分は未ステージとして残し、全体レビューは`git diff HEAD`と新規ファイルを対象にする。元worktreeのステージ済み差分とPhase 1保護対象76ファイルのhash一致、既存診断実行ファイルのhash一致、3 cache directoryの存続を再確認した。既存測定jsonl・成果物・成功ログは上書きしていない。

保護確認時点のworkspace実割当5,241,929,728 B（約4.88GiB）、再開後の全非loopback受信増分56,228,622 B、interface作成以来の総受信上界1,037,645,257 B。全体60GiB・新規取得2GiB以内、監視による停止なし。Bazel依存本体の新規取得、辞書/モデル取得は0。

証拠は`P2/a5-retry/logs/`の`retest.log`、`retest-metrics.json`、`attempt1-*`/`attempt2-*`、`test-summary.json`、3ターゲットの`*-test.log`/`*-test.xml`、`protection-check.json`。最終差分の空白・文書参照/コマンド構文とGit状態を確認して終了。commit/push/merge/rebase/PRは0、工程2〜6へ進まずレビュー待ちとする。

## A5残存ブロックの分離検討・停止境界検証（2026-11-05）

**最新判定：A5未達。安全な限定非同期案を本体へ採用する段階には至らず、故障注入と設計評価の結果を報告して停止する。**

ユーザーが、残るfilesystem/readlink/mutex等の調査、安全な最小構成の検討・実装・再検証を追加承認した。一方、安全な実装が成立しない場合、設計変更が大規模になる場合、またはA5未達の場合の停止を指定した。今回、検証処理だけをthreadへ移す単純案を診断内で試作・測定したが、破棄待機の条件を満たさなかった。実運用のthread/helper processは追加していない。承認範囲を超える工程2〜6・IME起動等へ進めていない。

### ブロック経路の再監査

| 経路 | 現状・判断 |
|---|---|
| `ReadKey` | `open`/`openat`によるdirectory/key探索、`fstat`、`read`。前後のdeadline確認ではsyscall内部の停滞を中断できない。FIFO/symlink等の拒否は維持 |
| peer実行パス検証 | 接続後の`readlink(/proc/PID/exe)`。SO_PEERCREDのUID/PID・key内PID・実体パスの検証を省略して解消する案は不採用 |
| mutex | 現在の専用transportはIPCPathManagerやProcessMutexを呼ばず、独自のmutexも持たない。従来経路のmutexを追加したり、thread間の結果受渡しに無期限mutex待ちを持ち込んだりしない |
| client構築 | default ConfigHandler/launcherを回避。既定キー取得は`system://`の組込keymapを読む経路。今回調べた既定経路ではprofileファイル読取りはない |
| version情報 | `Version::GetMozcVersion`は組込version文字列を返す。今回のfilesystem停滞とは別 |
| 破棄 | 正常なDELETE_SESSIONにも新しい接続・検証が必要なため、同じfilesystem停滞が破棄予算を超過させ得る |

### 評価した最小構成と採用しない理由

1. **検証だけを別threadへ移し、終了時にjoinする案**：key/peer検証は分離できるが、syscallが戻らなければstop要求だけでは終了しない。診断内のjthread試作で取消後の破棄待機が250msを超えた。`future`/timerの使用だけでも、この終了待機問題は解決しない。
2. **joinせずdetachする案**：InputContextへの反映を世代/weak参照で止めても、実行中のコード、addonのunload、FD、ジョブ上限と最終回収の寿命が残る。所有者を失ったthreadを放置する構成は採用しない。
3. **検証専用helper processへ分離する案**：IPCのキー送受信までWorkerへ移さず、検証済みの接続socketだけを親へ渡す候補。ただし、起動処理自身をUIでblockさせない手段、信頼できるhelperの配置/実行契約、同じ接続FDに対する検証証拠、FD受渡し、要求世代と取消、所有processだけの終了、非ブロックの終了回収、実I/O停止で終了未完了の場合の資源上限まで一体で設計・試験する必要がある。現行の最小修正へ局所的にthreadを足す規模を超えると判断し、今回の限定実装として独断で採用しない。

process方式を続ける場合、PID再利用を避ける所有権管理には[CLONE_PIDFD](https://man7.org/linux/man-pages/man2/clone.2.html)等と[pidfdによるsignal送信](https://man7.org/linux/man-pages/man2/pidfd_send_signal.2.html)を検討し、multithreadedなFcitx5から子processを作る場合はexecまでの処理を[async-signal-safeな操作](https://man7.org/linux/man-pages/man7/signal-safety.7.html)へ限定する必要がある。これらは参照した設計候補で、実装・動作確認済みの機構ではない。

### 故障注入と52ケースの再検証

追加した`//ipc:linux_blocking_boundary_probe`はLinux専用・manual・testonlyの診断実行ファイルである。既存のfactory注入境界に350msの停止を置き、期限を確認する位置へ戻れない状況を再現する。**実filesystemやreadlinkを実際に350ms停止させた試験ではない。** profile/keyとpeer検証の2行は、同じfactory境界で別々に実行したモデルであり、各syscallの個別実測として数えない。実IME、server、個人profile、socketへは接続しない。

| 診断ケース | 実測 | 判定 |
|---|---:|---|
| profile/key取得を模したfactory停止 | 350.121ms | false・空Outputを返すが250ms復帰未達 |
| peer実行パス取得を模したfactory停止 | 350.168ms | false・空Outputを返すが250ms復帰未達 |
| 正常session作成後、Close中の検証停止 | 350.112ms | Close=false、破棄予算未達。二重Closeは起こさない |
| 検証threadの停止要求後のjthread破棄 | 350.551ms | joinの待機により250ms復帰未達 |

診断の終了コードは2（ゲート未達）。遅い結果を公開しない安全条件は確認したが、時間条件を満たしたとはしない。診断内のsleep/jthreadは不適合案を示す有限のfixtureであり、本体へ追加した非同期Workerではない。外側runnerの10秒watchdogは当該診断子processだけを対象とし、A5の250ms条件の代用にはしない。

既存52ケースはソースを変更せず、`P2/a5-isolation/run_retest.py`で再実行した。従来の3テストターゲットに新しい診断ターゲットのビルドを加え、jobs=2・release_build・nocache_test_results・test_timeout=60・repository_disable_download・専用HOME/XDG/TMPDIR・予算監視を維持した。初回sandbox内のBazelは既知のNetworkMetricsCollectorエラーで終了37。sandbox外再試行の自動承認審査が一度timeoutしたが、許された1回の再試行で実行できた。最終build/testは終了0、Bazel実時間26.976秒、runner経過40.772秒。

| 回帰ターゲット | ケース数 | 結果 |
|---|---:|---|
| `//ipc:linux_deadline_test` | 21 | 全成功 |
| `//client:client_test` | 30 | 全成功 |
| `//ipc:ipc_test` | 1 | 成功 |
| 合計 | 52 | failure/error/disabled=0 |

通常要求20回の最大0.442881ms、断片応答100.999983ms、単一client破棄100.525715ms、20client一括破棄100.452359ms、session/設定/キー累積100.388051ms、無応答100.379563ms、送信backpressure100.469345ms、queue飽和接続0.121954ms。これらは既知のsocket故障試験の値であり、上の検証処理停止ケースを除外してA5合格にはしない。実Fcitx5 loop・cold start・実serverは今回も起動せず未検証。

### A5全条件の判定

| 条件 | 判定 |
|---|---|
| 通常要求全体100ms | 合成peerの正常20回では達成。検証処理の停止を含む一般経路の保証は未達 |
| 障害時loop復帰250ms | socket故障のfake dispatchでは達成。検証停止350msにより**全体では未達** |
| 起動/再接続 | 通常経路で他製品を起動/終了しない既存境界は保持。UI外で準備から復旧まで完了するlifecycleは未実装 |
| 取消/破棄/終了 | Output非公開・二重破棄抑止・既存の共有終了予算は保持。検証処理停止と検証thread joinの時間条件は未達 |
| InputContext寿命/未確定文字列/重複確定排除 | 今回はUIへ結果を返す新callbackや本体Workerを追加していない。実InputContext統合は未実装・未検証であり、完了扱いにしない |
| 接続先検証/他IME不干渉 | 既存の検証を変更・省略していない。fakeの負試験は再成功。実ホスト共存は未検証 |

**A5未達を受け、今回の指示の停止条件を適用する。** 次の候補は検証専用processの配置・起動・FD受渡し・取消・回収をまとめた設計レビューである。検証省略、待機閾値の緩和、detachによる資源放置で先へ進めない。

### 変更・保護・証拠

今回の変更は`src/ipc/BUILD.bazel`のmanual診断ターゲット、`src/ipc/linux_blocking_boundary_probe.cc`の新規診断、本書への追記だけ。本体のdeadline/接続先検証/client/既存21テストは変更していない。

開始時のステージ済み差分・未ステージ差分・9パスの本文・直前のテスト実行ファイル/ライブラリは`P2/a5-isolation/baseline/`へ保管した。ステージ済み5ファイルのindex差分は不変。以前の未ステージ9パスのうち7パスは本文hash不変で、BUILDには新規ターゲット、本書にはこの節だけを追加した。既存結果書本文・旧ログを上書きしていない。Phase 1保護対象76ファイルのhash、元worktreeのステージ済み差分、3 cache directoryの存続も再確認した。

記録時のworkspace実割当5,249,105,920 B（約4.89GiB）、今回baseline後の全非loopback受信増分51,828,484 B、interface作成以来の受信上界1,185,266,161 B。60GiB/新規取得2GiB以内で監視停止なし。辞書・モデル取得/再生成、依存本体の新規ダウンロードは0。

証拠は`P2/a5-isolation/logs/`の`retest.log`/`retest-metrics.json`、`test-summary.json`、3ターゲットの`*-test.xml`/`*-test.log`、`blocking-boundary-probe.jsonl`/`.stderr`/`-run.json`、`protection-check.json`。runnerは`run_retest.py`/`run_probe.py`。HEADは基点のまま、今回の変更も未ステージ。commit/push/merge/rebase/PR、IME起動、sudo/apt、ホスト設定変更、工程2〜6/2B/2C/3は0。レビュー待ちで停止する。

## 非同期化境界の設計レビューとGit反映承認（2026-11-09）

**判定はA5未達・工程1停止を維持する。** ユーザー指定の既存worktreeで、AGENTS.md、PLANS.md、Phase 2計画、本書、専用client/transportと既存証拠を読取り、方式比較・最小実装範囲・再検証案を報告した。レビュー中はソース・文書変更、ビルド、追加取得、IME起動、システム変更、Git反映を行っていない。既存52ケースの成功記録を参照したもので、今回の再実行結果ではない。

### 設計上の結論

| 方式 | 評価 |
|---|---|
| 事前検証・準備状態への分離 | 入力経路の処理削減に必要だが、準備処理自体の実行場所・取消・回収は別途必要。metadataのキャッシュだけでは新しい接続の検証にならない |
| 専用Worker thread | UIから待ちを移せるが、停止中のfilesystem I/Oをstop tokenで終了できず、join/unload待ちが残る。detachによる放置は採用しない |
| 検証専用helper process | 最小候補として条件付き推奨。profile/key読取り・接続・peer検証を隔離し、検証した同じsocket FDを親へ渡す。既存deadline付き送受信と同期キーAPIを維持できる |

通常キーだけでなく、CREATE/SET_REQUEST、readiness/管理RPC、DELETE/一括破棄が同じfactoryへ到達する。open/openat/fstat/read/readlinkに加えてFD終了も隔離境界へ含める。専用transportにIPCPathManager/ProcessMutexの利用はないが、従来経路へのfallbackを復活させない。共通CreateSessionの失敗ログにも到達するため、同期ログsinkの出力・ロック待ちを追加の監査・故障注入対象とする。既定keymapは組込データであり、個人profileの読取りとは区別する。

helperの検証依頼・FD受信・CREATE/SET_REQUEST/KEY・送受信は同じ外側の100ms期限を共有し、親はnonblocking制御channelを残時間だけ待つ。helper未準備・回収待ちは準備状態へ戻し、新規キーを待たせない。SCM_RIGHTSのFD移譲、要求番号・helper/endpoint世代・期限を照合し、取消後・不正な受信FDは閉じる。UID/PID、key、実行パス、protocol/product versionの検証は省略しない。InputContext/UIへhelperから直接アクセスせず、通知時に生存・focus・epoch等を再確認する。結果不明のキー・commitを再送しない。

一接続一要求のprotocolと直列server loopにより、未使用接続の大量先行準備は後続要求を妨げ得る。全IPC基盤やserver protocolの再設計は提案範囲に含めない。Linux限定targetと明示opt-inを維持し、Windows/macOSの実行成功は未検証とする。

### 実装前に解決すべき事項と再検証案

最大の設計ゲートは、helper起動でUIを止めない方法と、割込み不能I/O中のhelperをaddon unload後も所有・回収する責任主体である。pidfd等による自分のhelperだけの識別、非ブロック回収、有限のhelper/要求数が必要。未回収helperの代替を増殖させない。これが新しい監督基盤なしで成立しなければ、最小修正案として停止する。親の250ms復帰とprocess回収完了は区別する。DELETE結果不明時のserver session残存・最大64session問題も残る。

実装候補は`src/ipc/linux_deadline.{h,cc}`の分離、新規Linux専用helper/管理部、`src/client/linux_fcitx_client.cc`/`client.h`の接続、`client.cc`の専用失敗ログ経路、関連BUILDと限定テスト。順序は起動/回収契約の確定、実FD移譲と異製品拒否、単一deadline統合、準備/失敗/Close、故障注入と52ケース回帰とする。helper実装や工程2〜6の製品移植を開始したものではない。

再検証は各I/O境界の350ms/解除待ち、起動失敗・exec停止、検証/FD受信/各RPCの累積遅延、key/PID/peer差替え、不正・遅延FD、制御channelのbackpressure、mutex/ログ停止、IC取消・一括Close・addon終了・未回収helperを対象とする。要求全体と次dispatchまでを別々に測定し、通常100ms・障害復帰250msを維持する。実I/O停止の試験はモデル注入と区別し、分離方法・権限を別途定める。実Fcitx5/実server、cold start、preedit保護と取消UI、他OSは引き続き未検証。

### 今回のGit反映範囲

レビュー後の追加指示により、既存13パスの工程1差分を作業ブランチへコミット・プッシュすることと、今後の承認済み作業完了時に作業ブランチへ都度反映することが承認された。新しい指示をAGENTS.mdへ記録し、PLANS.md・Phase 2計画の最新承認状態と本節を整合させる。過去節のcommit/push未実施・禁止は、その時点の履歴として保持する。

今回の新規編集はこの4文書のみ。既存ソース10パスは変更せず、保存済みXMLの21+30+1ケース成功とA5停止診断を照合し、差分・空白・文書参照・Git反映範囲を確認する。再ビルド・再テストは行わず、基点mainへのmerge/rebase、PR、helper実装、IME起動、システム変更、工程2〜6/2B/2C/3へは進まない。元worktreeの変更とPhase 1資産・既存ログ/測定値を保持する。実際のcommit SHAとpush後のリモート一致は完了報告に記録する。

## helper process限定PoC（2026-11-11）

**判定：PoCの合成条件では時間目標を満たした。A5本実装・2A全体は引き続き未達で、工程1停止・レビュー待ち。** ユーザーは非ブロッキング起動、SCM_RIGHTS、取消、終了回収、増殖防止に限定したPoCと故障注入、結果記録、作業ブランチへのcommit/pushを承認した。基点は`feat/ubuntu-phase2a` / `bcf263b2a45da51596c4cfbdbf86a9c3004e76a9`、remote mainは`b489fca1561bf12ff6b43205378220163d71c21c`。開始時の作業worktreeはclean。

PoCは`tests/ubuntu/test_linux_helper_poc.py`だけで完結するLinux用の単一スレッド診断であり、Bazel製品target、既存client/transport、Fcitx5、実server、個人profileに接続しない。親はsocketpairを作りfork後すぐに戻り、子がexecする。helperは合成socketpairの片方をSCM_RIGHTSで送信し、親はgeneration、FD数、切詰め、CLOEXECと単一の絶対deadlineを確認する。取消はcontrol channelを閉じ、所有する直接の未回収子をpidfdでSIGKILLする。waitpid(WNOHANG)が終了を確認するまで同じownerは新しいhelperを作成しない。失効済み・過剰FDやqueued FDの破棄、通常転送後の通信、再起動とFD数の保持を試験した。

### 最終測定

`/usr/bin/python3 tests/ubuntu/test_linux_helper_poc.py`を、専用socketpair以外のIPC・ネットワークを使わずsandbox外で実行。8ケース成功、所要2.013秒。時間はmonotonic clock、呼出し開始から親の復帰まで。過去の52ケースは今回再実行していない。

| 合成条件 | 実測 | 判定 |
|---|---:|---|
| 正常fork/exec・SCM_RIGHTS転送・synthetic応答、20回の最大 | 43.832ms | 100ms以内 |
| 子のexec前に350ms停止、親のfork/start復帰 | 0.449ms | 100ms以内 |
| 上記停止中のdeadline打切り | 100.277ms | 250ms以内 |
| 検証処理に相当する箇所を350ms停止しdeadline打切り | 100.203ms | 250ms以内 |
| 上記の親復帰後からwaitpidによる子回収 | 5.199ms | 当該試験では回収成功。親の復帰時間とは別 |
| 明示取消 | 0.666ms | 250ms以内 |
| exec失敗 / helper即終了 | 1.015 / 37.946ms | 250ms以内、回収成功 |

両350ms停止の直前にhelperから到達通知を受けたこと、明示取消後の100回の起動拒否、検証待ち失敗後の回収前起動拒否と回収後再起動、異なるgeneration、余分なFD、受信前にqueueへ届いたFDの取消、20回の異常FD転送後の親FD数一致も確認。試験内の2秒回収watchdogは診断終了のためであり、250msの親復帰の代用ではない。

初回の既定`python3`はconda Pythonに`os.pidfd_open`がなく失敗。`/usr/bin/python3`ではsandboxが継承Unix socketの操作をEPERMで拒否し正常転送が失敗したため、同一試験をsandbox外で実行した。これらの失敗は最終成功と区別する。既存buildifier/IPC実装・52ケースの成功記録は変更していない。新規依存、辞書・モデル取得、Bazel再ビルド、IME起動、システム変更は行っていない。

### 限界と次のレビュー点

- 停止は`time.sleep(350ms)`によるモデルで、実filesystem、readlink、execのカーネル内停止や割込み不能D状態ではない。SIGKILL後の実際の回収期限は保証できない。
- FDはsynthetic socketpairであり、profile/key、SO_PEERCRED、peer PID・実行パス・製品IDの検証や、検証済み実接続FDの移譲を証明しない。SCM_RIGHTS前後のTOCTOU、悪意のあるhelperや各種不正ancillary dataの完全な処理は未検証。
- `fork`/`exec`は診断用の単一スレッドPython実装。forkからexecまでPythonコードが動くため、マルチスレッドFcitx5内でのasync-signal-safeな起動方式を示すものではない。fork/pidfd_open自体のカーネル待ちもdeadlineで中断できない。exec前停止は親側で待っていないことのモデルである。
- このownerは回収まで生存する前提。addon unload・Fcitx5終了後も回収責任を持つ主体、長期停止時の資源上限の実運用、InputContext寿命・preedit・重複確定、実server性能・既存client deadline統合、Windows/macOSへの影響は未実装・未検証。子が終了不能なら新規作成を止めるが、回収完了を保証しない。
- 通常100ms・障害250msは限定診断の実測であり、実Fcitx5 event loopの次dispatchや実IMEの要求全体ではない。helper採用、A5合格、工程2〜6・2B/2C/3への進行を意味しない。

## A5 lifecycle再検討とPoCの軽量CI組込み（2026-11-11）

**最新判定：安全なunload後の回収責任を確定できず、ユーザー指定の停止条件に該当。A5未達・工程1停止を維持する。** 今回の承認対象は、マルチスレッドFcitx5からの起動、addon unload後を含む所有/取消/終了回収、検証済み接続FDの移譲の3点を一体で成立させる設計と、その成立範囲の隔離実装・検証、既存PoCの軽量CI組込みである。基点は`ac608bfe29906efb8b525b60eddb7214473b72d8`、リモートmainは`b489fca1561bf12ff6b43205378220163d71c21c`。対象worktreeは開始時cleanだった。

### 設計監査と停止理由

- 既存Python PoCは単一スレッドの直接の子をownerが生存中に回収する前提で、fork後にPythonコードを実行する。マルチスレッドFcitx5での安全なfork/execやaddon unload後の所有権を証明しない。
- UbuntuにあるFcitx5 5.1.19の`EventLoop`公開APIはIO/time/defer等を提供するが、addonより長寿命の子の所有・回収サービスを示さない。公式の[5.1.19 startProcess実装](https://github.com/fcitx/fcitx5/blob/5.1.19/src/lib/fcitx-utils/misc.cpp)は親が`waitpid(..., 0)`で中間子を待ち、helperの所有handleを返さない。event loop上の非ブロッキング起動と所有権契約の代わりにはならない。これは同APIが他の仕組みを提供しないことの網羅的証明ではない。
- 直接子をpidfdで識別し、期限切れ時は取消・SIGKILL、`waitpid(WNOHANG)`で回収確認し、回収前は同一ownerで次の子を起動しない契約は、ownerが生きている間の候補。SIGKILLは割込み不能I/O中の即時終了を保証せず、pidfd自体もwait/reapの責任を引き受けない。Fcitx5の別のSIGCHLD処理との共存、既存のownerより長いlifetime、unload後に継続する回収先が未確定である。
- 検討候補は、addonとは独立した生存期間を持つ信頼できる監督主体がhelperを所有し、channel切断で取消、非ブロックにreapし、未回収時は全体の上限を保つ構成。別サービスやFcitx5本体への統合が必要か、その起動・クラッシュ・再起動・unload時の回収、親死亡時の再親化、namespace/subreaper、FDとコードの寿命を実環境で確定する必要がある。今回のシステム変更・製品統合禁止の範囲では、この主体を用意・検証できない。
- helper側で明示profileをfd基準で辿りkeyの権限/種類・PID・版を確認し、接続済みsocketのSO_PEERCREDと`/proc/PID/exe`を照合、その同一FDをSCM_RIGHTSで渡す案は候補に留まる。世代・期限・不正/過剰FDの拒否、所有権の移譲、プロセス終了・PID再利用・execと検証の競合、異製品拒否を同じ契約で検証しなければならない。実serverを使った版・session整合は今回検証できない。

3点を満たすlifecycleは確定していないため、新しい隔離helperや実peer検証への接続は実装しない。有限のfixtureを終了できたことを、addon unload後の回収保証やA5合格に読み替えない。通常要求100ms・障害時loop復帰250msの初期目標も維持する。52ケースの対象コードは変更せず、過去の成功記録を参照し今回は再実行していない。

### 既存PoCとCI

`tests/ubuntu/test_linux_helper_poc.py`を`.github/workflows/linux-light.yaml`に独立stepとして追加し、文書のみの変更でも実行する。Bazel限定テストの選択条件・依存取得・既存製品targetは変更していない。Python標準ライブラリのみ、合成socketpairのみで実IME・実serverを起動しない。[CI運用](ci-policy.md)にも対象を記録した。

ローカルでは`/usr/bin/python3 tests/ubuntu/test_linux_helper_poc.py`を以前と同じ理由でsandbox外で実行した。最初の実行は8ケース中2失敗（検証停止の到達通知が80ms以内に得られず、正常転送でも100ms以内にFDを取得できなかった）。同じ条件で再実行すると8ケース成功、正常20回の最大78.002ms、exec前停止の親復帰1.180ms、350ms停止時の親復帰100.166ms、回収確認5.158ms、取消0.958msだった。失敗を消去・閾値緩和していない。確認時load averageは5.59/2.39/1.79、CPU数14だったが、それが失敗原因と断定できない。一般OSのスケジューリングとプロセス起動費用により、この100ms試験が環境負荷に敏感であることは未解決。失敗runを含む結果はA5の目標達成の証明ではない。

YAML構文、追加step、トリガー/既存stepの不変性と`git diff --check`を検査する。actionlintは未導入で、追加取得・フルビルドは行わない。push後のGitHub Actions結果と静的検査は区別し、完了報告に記す。既存資産、元worktreeの未コミット変更を保持し、実IME起動、システム変更、工程2〜6/2B/2C/3、本格統合には進まない。

## A5方針変更：イベント駆動IPCの設計と隔離PoC

基点`1a3f25c7c653f8d7b2d923c4ed2816497bfa3672`、同worktreeは開始時clean、remote mainは`b489fca1561bf12ff6b43205378220163d71c21c`。ユーザーの追加指示で100ms/250msを参考値へ変更し、Fcitx5内で完結するイベント駆動IPCを第一候補にした。systemd・外部常駐サービスに依存しない。AGENTS.md、PLANS.md、Phase 2計画の現行契約を更新し、過去の結果は履歴として保持した。

詳細は[a5-async-design.md](a5-async-design.md)。IOイベント＋timer、worker、helper、準備分離を比較し、IC/要求世代、有限queue、preedit保持、一度だけのcommit/キー処理、取消/終了の所有権を記載した。入力/IO callbackのp99 5ms・最大20ms、heartbeat遅れp99 20ms・最大50ms等は低負荷時のレビュー候補であり、まだ確定基準ではない。通常要求1秒・準備2秒の期限も検討案であって、同期待機の許容時間ではない。100ms/250msの参考値と安全条件は削除しない。

### 新PoCと実測

`tests/ubuntu/test_async_ipc_poc.py`は単一スレッドselectors/socketpairの模型。別スレッド・子process・実server・Fcitx5を使わない。合成peerの遅延は同じloopの予定時刻で表し、UIは文字列/commit台帳で表す。recvはnonblocking、EOFで完了、4KiB上限のfixtureを用い、各dispatchで有限量を処理する。既存helper PoC・52ケース・製品ソースは変更しない。軽量CIへ独立stepを追加した。

sandbox内は送信EPERMにより失敗し、sandbox外で`/usr/bin/python3 tests/ubuntu/test_async_ipc_poc.py`を実行した。5テスト（不正/過大応答のsubcaseを含め6シナリオ）、3.322秒、すべて成功。

| fixture | 要求完了/打切り | 最大IO callback | 5ms周期の最大遅れ | 周期イベント数 |
|---|---|---:|---:|---:|
| 即応（10ms予定） | 10.319ms、commit 1回 | 0.047ms | 0.310ms | 107 |
| 350ms遅延 | 351.923ms、commit 1回 | 0.111ms | 0.337ms | 107 |
| 50ms後取消、350ms後に古い完了を模擬 | commit 0、preedit保持 | 0ms | 0.382ms | 108 |
| 不正応答 | commit 0、preedit保持 | 0.140ms | 0.294ms | 108 |
| 過大応答 | commit 0、preedit保持 | 0.077ms | 0.324ms | 108 |
| 無応答、450msで取消 | commit 0、preedit保持 | 0ms | 0.151ms | 108 |

正常/遅延応答の完了をさらに2回配送する模型でもcommitは1回、取消後の完了は0回であった。350ms応答待ちが他イベントの350ms停止を生じないことは、この模型で確認できた。旧100ms応答目標を超えたことだけでは、新しい応答性方針の不合格とはしない。測定は短い低負荷試験でp99を算出しておらず、全準備/アプリ入力/実Fcitx5の受入達成ではない。

### 残件・停止条件・保護

profile/keyの同期I/O・実peer検証・起動準備は非同期socketだけでは解決しない。timer/deferへの単純移動で解消したとは扱わない。実接続FDの安全な準備、cold start、ログsink、実Fcitx5のkey consume/forward順序、keyup・modifier・focus/Wayland差、unload時の資源回収とserver session残存は未検証。物理キー全面非同期化はこれらを確認するまで製品へ採用しない。旧helperの終了責任の未解決は残るがhelper自体は必須としない。

時間基準の変更を理由に入力消失・二重確定・古い応答・他IME干渉・無期限joinを許容しない。制御不能な準備I/Oや未確定のキー順序を製品へ接続する前に停止し再レビューする。今回の許可は設計と隔離PoCだけであり、新A5合格・本格統合・IME導入/起動・システム変更・次工程へは進まない。

YAML/inline構文・文書リンク・差分を検査し、対象変更のみcommit/pushする。actionlintは未導入。既存資産・元worktreeのステージ済み変更を保持し、辞書/モデル取得やBazelのフルビルドは行っていない。CI実行状態とpush後のremote HEAD一致は完了報告へ記載する。

応答到着前の進行も明示的なアサートに追加した最終再試験は5テスト成功、3.323秒。350ms遅延の完了355.108msまでに70回の周期イベントを処理した。全scenarioの最大周期遅れ0.324ms、最大IO callback 0.138ms、即応10.284msだった。上表は最初の成功測定としてそのまま保持する。

## 実Fcitx5 API限定検証（製品統合前）

**判定：実ライブラリ上のsocket待ち・取消・IC寿命の限定API検証は成功。準備I/Oと実アプリのキー配送契約は未解決で、A5実装への移行は保留・レビュー待ち。** 基点`bcfc5519fd80e7503515687db829dee3be35ebac`、remote mainは`b489fca1561bf12ff6b43205378220163d71c21c`。開始時worktreeはclean。ユーザー承認はAPI検証・故障注入・記録と作業ブランチへの反映まで。

### 実行した検証

`tests/ubuntu/fcitx5_api_probe.cc`を既存pkg-configのFcitx5Core/Utils 5.1.19、g++のC++20/O2/Wall/Wextra/Werrorで単独コンパイル。`/usr/bin/python3 tests/ubuntu/run_fcitx5_api_probe.py`が一時領域でビルドして最大15秒で実行・回収する。新規依存取得、Bazelビルド、Instance/IME/実server起動はない。9つのloopシナリオ＋InputContext契約試験と、全loop終了後のFD数不変を確認した。実装backendはsd-eventで、systemdサービスの利用・起動はしない。libuvは未検証。

| 実APIの合成シナリオ | 応答完了 | 最大IO callback | 5ms周期の最大遅れ | 周期回数 / commit回数 |
|---|---:|---:|---:|---|
| 即応（10ms予定） | 10.115ms | 0.022ms | 0.174ms | 108 / 1 |
| 350ms応答遅延 | 350.105ms | 0.031ms | 0.164ms | 108 / 1 |
| 350/410msの断片応答 | 410.110ms | 0.039ms | 0.178ms | 108 / 1 |
| 切断 | 確定なし | 0.038ms | 0.338ms | 108 / 0 |
| 無応答・450msで取消 | 確定なし | 0ms | 0.341ms | 108 / 0 |
| 50msで取消・古いDefer完了 | 確定なし | 0ms | 2.259ms | 108 / 0 |
| focusOut後の遅延完了 | 確定なし | 0.024ms | 0.343ms | 108 / 0 |
| IC破棄後の遅延完了 | 確定なし | 0.030ms | 0.375ms | 107 / 0 |
| 負例：Defer内の350ms停止 | 375.292ms | 0.028ms | **350.095ms** | 39 / 1 |

遅延応答の前に69回、断片応答の前に81回のheartbeatが進んだ。EOFからDeferへ完了を戻し、重複Deferでもcommitは一度だけ。取消/focusOut/破棄では世代・watch・focusで完了を拒否し、fixture preeditを保持した。Timer sourceを発火前に破棄して未発火を確認し、IO sourceを無効化してFDを閉じ、exitイベントでwatcherを停止、loop破棄後のFD数も一致した。実addonのunloadではなく独立プログラムの所有権試験である。負例は停止を正しく検出したという診断結果であって、350ms停止を許容するものではない。

初回sandbox内はsocket送信拒否からfixtureが失敗し、callback内例外をbackendがfatalとして扱った。callback外で失敗判定するよう修正。sandbox外実行の自動承認審査は一度timeoutし、許可された1回の再試行で実行できた。初回のsandbox外実行はTimer accuracy=0でcoalescingが入り周期条件に失敗。accuracy=1usを明示した最終実装では上記すべて成功。失敗を時間基準変更で隠していない。

### InputContext・キー契約：実行と静的確認の区別

実InputContextManager（instance()==nullptr）と合成InputContextのfrontend実装で、UUID検索・focusIn/focusOut・破棄後watch/UUID失効、KeyEventのrawKey/time/filterAndAcceptを実行。frontend用setBlockEventToClientでpress(123)→release(124)→commitのqueueと配送順序を実行確認した。focusなしのkeyEventはfalseだった。[公式5.1.19 InputContext実装](https://github.com/fcitx/fcitx5/blob/5.1.19/src/lib/fcitx/inputcontext.cpp)と導入済みヘッダーも照合した。

一方、実engineを通すkeyEvent/consumed判定、元の物理キーと遅延forwardKeyの等価性、Wayland/X11/アプリの順序・再入・modifier、実preedit描画、focus跨ぎの入力救済、実serverの版/session整合は未実行。frontend専用のblockerをaddonへ転用しない。forwardKey/commit自体のfocus保護を仮定せず、適用側の寿命/世代検査が必要。

### 準備I/Oの成立性・移行判定

IO/Timer/Deferのsocket段階は成立する限定実装候補。しかし同期open/openat/fstat/read/readlinkをDeferへ移すだけでは入力loopを止めることを負例で確認した。SO_PEERCREDの照合だけで実体パス検証を省略せず、cached metadataから別socketへ再接続して検証済みと扱わない。一接続一要求の現行protocolのため、新規接続の準備方式は毎回の実接続検証と両立する必要がある。安全な同一プロセス内準備workerの終了/コード寿命も未確定。実filesystemの停滞や実peer検証の障害注入は今回未実行で、負例のnanosleepはそのモデルに過ぎない。

100ms/250msは参考値、APIの低負荷短時間測定は新A5のp99や合格の証明ではない。準備I/Oと物理キー契約を解決するまでは本格統合へ移行しない。systemd・外部常駐サービスへ依存せず、A5合格/次工程はレビュー後とする。

軽量CIではFcitx5 5.1.19以上の開発ファイルが既にある場合のみ同じrunnerを実行し、未導入ならNOT EXECUTEDをnotice/summaryへ出す。apt追加をせず、step成功と実API成功を混同しない。YAML/runner構文・差分を検査する。既存52ケースの製品コードは変更しておらず、既存資産・元worktreeの変更を保持。実IME/Hazkey/システム設定変更、辞書/モデル取得、次工程は0。push後CI結果とremote HEAD一致は完了報告に記す。

## キー順序と接続準備の追加隔離検証

**判定：2課題の限定候補を実API・実syscallで検証したが、実engineの非同期consumeと製品workerの終了所有権は未解決。A5製品実装への移行は保留・レビュー待ち。** 基点`82877dd740cbfc8028baaa158ff4748095e78a67`、remote mainは`b489fca1561bf12ff6b43205378220163d71c21c`。AGENTS.md/PLANS.md/Phase 2計画とa5-async-design.mdを確認し、同じclean worktreeで開始した。

### キーの実APIと合成非同期方針

既存C++ probeに、Shift press→Shift付きA press/release→Shift release→x press/releaseの6件を受け付け、350ms後に直列完了する3モードを追加。元のrawKey・modifier・keyup・timestampを保存し、合成消費方針で先頭4件を転送、xは1回commitする。重複完了を2回呼んでも配送・確定は一度だけ。focus移動と、focusを一度失って戻した場合も、古いepochを適用しない。

| mode | 合成受付数 | 転送数 | commit数 | 救済レコード |
|---|---:|---:|---:|---:|
| stable | 6 | 4 | 1 | 0 |
| focus-away | 6 | 0 | 0 | 6 |
| focus-back | 6 | 0 | 0 | 6 |

実Fcitx5のKeyEvent/forwardKey/commitStringを実行したが、Instance/engineは起動しておらず`keyEvent`返却は全0。filterAndAcceptと消費の決定はテストが行い、engineの受付hookではない。実物理キーのpass-through後の遡及consumeを検証したものではない。文字データと保留入力をfixtureで保持する確認であり、実frontend/アプリの文字消失防止や入力救済完了ではない。Wayland/X11・modifierの実アプリ解釈・engine再入・実preeditは未検証。

### 準備worker候補の実syscall試験

`fcitx5_preparation_probe.h`を追加。同一プロセスの試験root ownerが1本のworkerとnotification eventfdを所有する。workerが専用mkdtemp内の実profile/keyをopen/openat/fstat/readし、private権限と通常fileを確認。実Unix抽象socketの合成listenerへconnectし、SO_PEERCREDのUID/PIDとreadlink(/proc/PID/exe)を照合し、検証した同一FDをrootへ移す。listenerは試験自身のprocessで、実serverは起動・接続しない。FD移譲は同一process内の所有権移動でSCM_RIGHTSではない。root完了通知は実Fcitx5 IO APIで処理する。

| 条件（350ms停止モデル含む） | 完了通知 | 周期回数 | 最大周期遅れ | 検証/適用 |
|---|---:|---:|---:|---|
| 正常private key・peer一致 | 350.757ms | 69 | 0.129ms | 成功/適用 |
| public key | 350.379ms | 69 | 0.100ms | 拒否/なし |
| key symlink | 350.349ms | 69 | 0.356ms | 拒否/なし |
| key内PIDと実peer PID不一致 | 350.457ms | 69 | 0.290ms | 拒否/なし |
| peer実行パス不一致 | 350.524ms | 69 | 0.113ms | 拒否/なし |
| 50msで模擬addon閉鎖、検証前取消 | 350.327ms | 69 | 0.068ms | 未検証/なし |
| 検証済FDを保持してから350ms停止、途中取消 | 350.443ms | 69 | 0.112ms | 成功/適用せず回収 |

完了までroot owner/通知sourceは生存し、完了確認後にloop外でjoin、FDをRAIIで回収。全試験後のFD数不変も成功した。取消時もworkerの終了を入力callback内で待たない点は確認したが、実addon unloadにこのroot ownerが存在することは未証明。実syscall自体を止めたのではなく、その前/後に有限sleepを入れたモデルである。

fixture keyはPID文字列で製品protobuf/版/prefixを扱わず、profile全祖先の不正やfile改変/exec/PID再利用競合も未検証。workerが実I/Oで永久停止した場合、このハーネスは終了を保証できず、外側runnerの15秒timeoutは製品の安全回収の代替ではない。無条件detachやaddon内の長時間joinへ進めない。Fcitx5内で完結する長寿命ownerの実装/終了契約が確定するまで製品移行しない。

### 検証と範囲

`/usr/bin/python3 tests/ubuntu/run_fcitx5_api_probe.py`をsandbox外で実行し、既存Fcitx5 5.1.19・g++ C++20/-pthread/-O2/-Wall/-Wextra/-Werrorで単独build。最終試験は既存9 loopシナリオ＋IC契約、追加3キーシナリオ＋7準備シナリオすべて成功。既存の遅延応答は350.108ms、断片は410.088ms。非ブロッキング8 loopの最大周期遅れ0.477msに対し、Defer内350ms停止の負例は350.070msの遅れを検出した。100ms/250msは参考値であり、p99/製品合格は判定しない。

軽量CIの既存API runnerが新headerを含めて実行する。開発ファイル不足の場合は従来通りNOT EXECUTED。製品ソース・既存52ケース・旧PoCを変更せず、辞書/モデル取得・全件回帰・実IME起動・既存設定変更は0。新規依存導入も行わない。構文/差分と既存資産保護を確認し、対象のみcommit/pushする。CIの実行状態・remote HEAD一致は完了報告へ記録する。

## 2A再開時の安全ゲート（2026-11-12）

### 承認・基点・作業範囲

ユーザーは2Aの残作業を一括承認し、通常の工程間レビュー停止を不要とした。製品実装・限定ビルド・stagingまでが範囲内である。一方、解決できない安全問題では停止する指示を維持。これに従い、工程1のworker終了とキー配送の安全性を先に調べた。承認済みの工程2〜6を「未承認」と取り違えて止めたものではない。

開始HEAD/remote作業ブランチは`8f39184501cadca22666ae50e9f0533e991704cb`で一致、originは`git@github.com:Minoru-kuma/mozkey_forubuntu_mk.git`、remote mainは`b489fca1561bf12ff6b43205378220163d71c21c`。既存`feat/ubuntu-phase2a`worktreeはcleanだった。AGENTS.md・PLANS.md・Phase 2計画/結果・A5設計・CI運用・既存C++/Python PoCを確認した。mainとの統合、rebase、force push、PR作成は行わない。

### 実装・故障注入と測定

新規`tests/ubuntu/worker_owner_fixture.cc`と`fcitx5_owner_gate.h`を既存C++ runnerへ接続。Fcitx5 Libraryの既定PreventUnloadHintによるコード保持と、owner破棄時のjoinによるloop停止を分けて検証した。ソース確認は[公式5.1.19 loader](https://github.com/fcitx/fcitx5/blob/5.1.19/src/lib/fcitx/addonloader.cpp)・[manager](https://github.com/fcitx/fcitx5/blob/5.1.19/src/lib/fcitx/addonmanager.cpp)と導入済みヘッダーに基づく。実AddonManager/Instance/IMEは起動しない。

`/usr/bin/python3 tests/ubuntu/run_fcitx5_api_probe.py`で一時領域に負例.soとprobeを順番にコンパイル。既存Fcitx5Core/Utils 5.1.19とg++ C++20/-pthread/-O2/-Wall/-Wextra/-Werrorを使用。buildは同時1件でjobs=2以下。停止中I/Oの代わりに350msの有限sleepを入れたモデルで、無期限停止やcold filesystemの直接試験ではない。

| 測定対象 | 実測・判定 |
|---|---|
| コード保持後、10ms timerからowner破棄 | destructor 340.195ms、5ms heartbeat最大遅れ340.208ms、41周期。join方式を製品用として拒否 |
| 非同期socketの正常/遅延/断片/切断/無応答/取消/focus/破棄 | 即応10.057ms、遅延350.065ms、断片410.046ms。8条件の最大heartbeat遅れ1.237ms。取消/focus/破棄のcommit 0 |
| Defer内350ms停止の既存負例 | heartbeat遅れ345.078ms。負例を検出 |
| 既存3キー条件 | stable:受付6/転送4/commit1。focus-away/back:転送0/commit0/救済6。engine返却は全0で、受付方針は合成 |
| 既存7準備条件 | 350.169〜350.392ms、各69周期、最大heartbeat遅れ0.438ms。正常だけ適用、権限/symlink/PID/exe不一致は拒否、取消後の検証済FDは回収 |

この実行の`FCITX5_API_PROBE PASS`は期待した負例拒否と既存fixtureの成功を示す。A5/製品試験の合格を示さない。コードpinは確認できたが、ownerの安全な終了を自動的に保証しない。参考100ms/250ms超過だけで不合格にしたのではなく、joinがloopを占有することを問題とした。最終的なFD回収検査は新しいownerゲートも含めて行う。

FD数の検査範囲をownerゲートの前から全試験後まで広げた最終再実行も成功。owner破棄339.682ms/heartbeat遅れ339.682ms、非同期8条件の最大遅れ2.547ms、350ms応答350.055ms、断片410.077ms、Defer負例の遅れ350.082ms。準備7条件は350.240〜350.437ms/各69周期/最大遅れ0.281msだった。ゲートを含めてFD数は不変で、全workerを終了回収した。負例の有限350ms停止を回収できたことを、実I/O永久停止の回収保証に拡張しない。

### 未解決と安全停止

単純joinは長時間停止、所有を捨てたdetachはデータ寿命を保証しない。プロセス寿命の専用registryは代替候補であり、一般的な実現不能は断定しない。ただし永久停止・addon再ロード時の上限・終了時の静的破棄/通知先失効を含む所有/回収を立証できていない。Fcitx5本体や既存環境へ回収機構を追加する変更は今回の範囲外。

さらに合成キーキューの「救済6件」は、focus移動/IC破棄後に実アプリへ安全に一度だけ届ける証拠ではない。同期KeyEvent返却と非同期consumed判定の間を接続する受付/保護/配送契約が未完成。frontend専用blockerや古いICへの無条件配送は採用しない。製品protobuf、専用profile/prefix/版、実serverへの接続準備と実sessionも未統合。このまま製品へ接続する安全性を保証できず、ユーザー指定の安全停止条件を適用した。

工程2〜6の製品変更・製品ビルド・専用stagingは実施していない。負例.soは一時fixtureであり、インストール入力ではない。1000要求/p99/CPU負荷、2s停滞、実filesystem停滞、Wayland/X11アプリ配送、実addon load/unload、実IME/server起動は未検証。既存52ケースの製品ソースは変更せず、過去の52成功は保持するが今回再実行したとは扱わない。

### A1〜A7と2B移行

| 条件 | 状態 | 証拠・不足 |
|---|---|---|
| A1 基点・由来 | 部分実施 | 固定SHA・既存環境/辞書hash・76資産を保持。製品採用ファイル/ライセンスmanifestは未作成 |
| A2 独立性 | 未達 | 専用ID/profile/IPC/exportと製品異接続負試験は未実装。今回他IMEに接続/変更しなかったことと区別 |
| A3 ビルド | 未達 | 製品.so/server/tool/stagingなし。単体fixtureのビルド成功で代替しない |
| A4 callback | 未達 | 既存API/epochの限定fixtureのみ。製品protocol全フィールド/UI/候補経路は未統合 |
| A5 IPC応答性・安全 | 未達 | socket段階は局所成立、owner join負例は不適合。入力保護/配送・製品IPC準備/終了契約が未解決 |
| A6 既存回帰 | 部分実施 | 既存52成功資産は保持。今回は関連C++ fixtureのみ。製品独立設定OFF/ON・package回帰・全OSは未実施 |
| A7 資源・保護 | 今回の範囲で充足 | 既存資産/元worktree差分を保持。新規依存/辞書/モデル取得なし。jobs上限内。設定変更/実IME起動なし。製品未作成部分の安全性を示すものではない |

2A未完了、2B移行不可。全6系統フルCIは2A完了条件に達していないため今回は起動しない。通常pushのLint・限定Linux・Zenz軽量CIと、ローカルの実API試験を区別して完了報告する。Ubuntu 24.04の軽量CIが実APIを開発ファイル不足でNOT EXECUTEDとする場合は、成功扱いで上書きしない。

保護確認では`P2/logs/baseline.json`の76ファイルすべてSHA-256一致、元worktreeのステージ済み/未ステージ差分hashも一致。`.local`全体は3,993,184KiB（約3.81GiB、60GiB未満）で、新規大容量取得は0。構文・参照先・差分検査を行い、このタスクのテスト/文書だけを明示してcommit/pushし、remote HEAD一致とpush後の軽量CI状態を完了報告へ記す。

## 新A5方針と独立工程の実装（2026-11-12追加指示）

### 承認・基点

今回の指示は、打鍵→ひらがな300ms未満を暫定目安、ライブ変換500ms程度/1秒前後を測定評価、通常終了のみ400msまで待機可へ変更した。focus移動・IME切替は終了予算の対象外。旧100ms/250msは参考値で、数値超過だけで全工程を停止しない。A5未達でも独立工程2〜6を進め、工程間レビュー待ちを挟まない。未達条件を合格にせず、実IME起動・導入/既存設定変更・sudo/apt・2B以降・main統合を行わない。

同じworktree/`feat/ubuntu-phase2a`、HEAD `2a74875292b299f5c5ca758b8c212f89ab70980b`、開始時cleanで継続した。remote mainはGitHub APIで`b489fca1561bf12ff6b43205378220163d71c21c`を再確認し、mainのAGENTS.mdも読んだ。元worktree `adopt_ubuntu`の未コミット変更・Phase 1資産を保護した。以下は「2Aを完了した」報告ではなく、今回実施できた製品分離/ビルド/限定試験/stagingと未達の記録である。

### 工程別の実装

| 工程 | 今回実施した範囲 | 残る製品接続 |
|---|---|---|
| 1 | 新A5条件をAGENTS/計画/設計へ反映。プロセスroot所有の単一worker、取消、終了待ち、実検証済FD移譲を実装/隔離検証 | 実AddonManagerの終了順序、製品依存runtime終了との競合、実キー消費/配送 |
| 2 | `--//:linux_mozkey=true`で製品名・server/tool/renderer名・ready event prefix・profile・抽象IPC prefixを分離。旧profileを探索/移行しない。設定OFFは従来のまま | 全ID/起動可能経路の最終棚卸し、server/tool側の全private-path/TOCTOU監査、実共存 |
| 3 | 固定SHAから22ファイル選択移植、direct client除外、来歴とBSD/LGPL別の通知・本文を保持。専用.so/server/toolとfrontend/準備ライブラリをビルド | `.so`のfactoryは常にload拒否。機能完成したfrontendではない |
| 4 | 完全なcallback commandコピー、consumed=false対応、monotonic timer/epoch/取消、16回連鎖制限、共通応答経路を実装。focus/IME切替の同期RPCを除去し、所有preeditは保持 | senderは移植した同期interfaceのまま。非同期session・候補世代・部分応答/UI全体の統合試験 |
| 5 | 実キー変換/Space/control/keyup/履歴reset/Unicode/周辺文字範囲を限定試験。clipboard fallbackとpassword/sensitive周辺取得を抑止。設定/toolパスとgettextを専用化 | live ON/OFFの一貫設定・実表示、再変換/マクロ継続・削除/救済の全契約、frontendへの実配送 |
| 6 | 専用`stage_inputs`とstagingスクリプトを追加。作業領域へ無効化した成果物・定義・icon・通知・frontend sourceを配置し、manifest/ELF/依存/export/hashを検査 | 導入可能成果物の完成、全6系統CI、2B向けロード試験の前提充足 |

### ビルド・profile・IPCの分離

`src/BUILD.bazel`のbool flagは既定falseで、Linux constraintとのANDだけで`MOZKEY_LINUX_BUILD`を伝搬する。Android/Windows/macOSへ定義せず、新規Fcitx targetはmanual/opt-in。Fcitx5Core/Utils/Configのrepoを追加したが、clipboard module/SDKの追加導入は不要。既定packageや既存依存版は変更していない。

| 項目 | 専用設定ON |
|---|---|
| 製品/実行名 | Mozkey / mozkey_server / mozkey_tool。未梱包rendererもmozkey_rendererとして旧製品へfallbackさせない |
| 実行時配置 | `/usr/lib/mozkey/mozkey_server`、`/usr/lib/mozkey/mozkey_tool`。`config.bzl`の固定値を共有。提案されていたserver_dir flagは未実装 |
| profile | 絶対XDG_CONFIG_HOME配下のmozkey、なければHOME/.config/mozkey。HOMEなしはgetpwuidのhome/.config/mozkey。旧.mozcの存在を優先しない |
| IPC | `\0tmp/.mozkey.<key>.<channel>`。通常IPCPathManagerとLinux専用deadline transportの両方を同じ条件で変更 |
| Fcitx ID/登録 | addon/inputmethod/factory V2=mozkey、Library=fcitx5-mozkey、property/action/icon/domainもmozkey固有。C++内部のmozc名は保持 |
| frontend設定 | conf/mozkey.conf、sessionはIC別。旧configやclipboardは読み込まない |

名前を分けただけでA2全条件合格とはしない。既存ディレクトリ権限・symlink/名前置換競合、profile解決失敗時の全呼出し側、renderer/GUI起動可能経路等の最終監査は残る。実行禁止のstagingであり、server/toolも起動していない。

初回ビルドは生成辞書4入力の不足で失敗。Phase 1の`data/dictionary_koyasi/generated/`内12ファイルをコピーして再利用し、新規取得は行わなかった。製品defineによるcache差分のため内部datasetの再生成はローカルで発生した。raw daily入力の再取得/再生成やモデル取得ではない。辞書を埋め込む専用serverをビルドし、IBus用mozc.zipをインストール入力へ流用していない。

既存Bazel 9.0.2/Bazelisk、GCC 15.2.0、Fcitx5 5.1.19、Phase 1 repository/disk cacheを使用し、全ビルドを`--jobs=2 --repository_disable_download`と60GiB/2GiB受信上限監視付きで実行した。最終`//unix/fcitx5:stage_inputs`は成功（約20秒、cache再利用）。通常のserver/tool/.soの初回成功は約360秒。ログは`P2/logs/product-build*.log`とmetrics JSONに保持する。

### worker・接続準備・取消・通常終了

`PreparationWorker`のrootはheap上にプロセス寿命で1個存在し、std::threadを直接所有する。所有者なしのdetachは使わない。addon側handleの破棄は取消だけで、joinしない。停止中の追加Startは拒否し、完了後にworkerがroot slotを解放する。通知先はstate所有のeventfdで、addon/loop破棄後にも別用途で再利用されたFDへ書き込まない。workerはIC/loop/addonを参照せず、結果FDの未移譲/取消/移譲後の所有を分ける。

`StartConnectionPreparation`はendpointの値コピーを渡し、worker内で実key protobufとpeer/版を検証する。`PrepareLinuxDeadlineSocket`は既存検証を維持し、protocol/product版も確認して、接続した同一FDを返す。接続準備だけでapplication requestは送らない。受取後に再connectしない。検証後のTOCTOU/exec/PID再利用を全解決した主張ではない。

正常終了の待機APIは実プロセス終了だけに限定し、390ms待機＋10msの余裕とした。focus/IME切替/addon handle破棄では呼ばない。timeout後もrootが所有し、同期待機を続けない。コード保持はFcitx5既定PreventUnloadHintを前提とし、実Libraryラッパーunload/reloadで確認した。実AddonManager/IMEのload/unloadそのものは未実行である。

| 実Fcitx5/終了fixture | 実測・結果 |
|---|---|
| 350ms停止中のhandle取消/破棄 | 0.004ms、5ms heartbeat最大遅れ0.218ms、109周期。追加Start 1,000回を拒否、完了時に資源回収 |
| 通常終了・350ms処理 | 待機349.170ms、完了を確認し正常C++終了 |
| 停滞・3.5秒処理中に通常終了 | 390.075msで待機打切り、完了=falseを区別し、試験プロセスは正常終了。_Exit回避は使用しない |
| 合成250ms応答 | 250.073ms、89周期、最大周期遅れ0.085ms |
| 合成500ms応答 | 500.043ms、139周期、最大周期遅れ0.151ms |
| 合成1秒応答 | 1000.050ms、239周期、最大周期遅れ0.164ms |

250ms応答は実打鍵→ひらがな表示ではなく、500ms/1秒も実ライブ変換表示ではない。350ms/3.5秒の停止は有限sleepによる故障モデルで、実kernelのD状態や永久停止を再現したものではない。製品protobuf処理/依存ライブラリの終了競合やcold start/負荷時の尾部遅延は未検証。400msの設定値を全条件の実時間上限保証へ読み替えない。

旧owner destructor joinの負例とDefer内350ms停止も残し、通常入力loopを止める構造を引き続き検出する。これらを「通常終了400ms以内だから通常入力でも許可」と扱わない。全fixture後のFD数不変も成功した。ログは`P2/logs/a5-new-api.log`。

### 限定試験

| 構成 | 実行対象・結果 |
|---|---|
| 専用設定OFF | system_util 2、process_mutex 3、ipc_path_manager 4、ipc 1、linux_deadline 21、client 30の**61ケース成功** |
| 専用設定ON | system_util 3、process_mutex 3、ipc_path_manager 5、ipc 1、linux_deadline 21、client 30、callback 5、準備境界5、frontend境界6の**79ケース成功** |
| 既存52ケース | linux_deadline 21＋client 30＋ipc 1をOFF/ONで確認。診断資産・旧数値アサートは削除しない |
| 実API runner | 既存12 loop条件（追加3応答遅延を含む）、IC契約、3キー/7準備条件、所有負例/新root候補、2終了条件が成功 |

callback試験はconsumed=false・完全なcommandコピー・0ms defer・一度だけの配送・取消/無効context/置換/破棄・16回上限・非対応command拒否を確認した。接続試験は実private profile/key protobuf・UID/PID/exe/版からの同一FD移譲、要求未送信、CLOEXEC/nonblocking、wrong exe/版/public key拒否、**旧製品prefixだけに置いたsocket sentinelへの未接続**を確認した。sentinelも試験自身のlistenerで、実Hazkey/Mozc/serverを起動/接続していない。

frontend境界6ケースは実移植handlerの先頭a/Space、control chord/keyupの二重要求抑止、修飾履歴reset、Unicode compose保持、選択範囲のUnicode文字数とsigned overflowを確認した。GetKeyEventの返却はprotocolに送るかの判定であり、Fcitxのconsume/pass-throughの代替ではない。実アプリのkeyup/modifier配送は未検証。

試験用visibility・補助関数名・status assertion、0400保存keyへの故障注入fixtureは初回失敗後に修正し、最終成功と区別してログを保持した。必要な再実行ではBazel cacheを再利用し、全件回帰やローカルの全OSビルドは行わなかった。

### staging・静的検査・再現

`tools/ubuntu/stage_phase2a.py`は指定先が存在すれば拒否し、一時treeで準備してから配置する。ELF64/x86_64、NEEDED、RPATH/RUNPATH、exportを静的検査し、binaryは実行しない。manifestにソースrevision/dirty状態、build設定、各相対配置先/hash、埋込みdataset hashを記録する。実行時pathにP2_STAGE/checkout/Bazel出力を埋め込まず、3 ELFのRPATH/RUNPATHは空だった。

候補staging `P2/staging-candidate`は47ファイル/約46MiBでhash照合成功。その後の来歴本文/境界試験追加を含む最終stagingは新しいディレクトリへ作る。最終manifestのrevisionをcommit後のHEADへ合わせ、完了報告で配置先を示す。両方とも`INCOMPLETE_NOT_FOR_IME_LOAD`であり、factoryは常にnullptr、addonはEnabled=False。無効化を外すだけで使えるIMEではない。

| ELF | SHA-256 |
|---|---|
| mozkey_server | `ca48bf99d5518790d6eda427a897ce4c9506ea9528dfba5e00234e8f7733633f` |
| mozkey_tool | `3fae3bc04976ce1df115fcc245e3dcc2a9b23e1b5790b47f3126852ece4e0bc4` |
| fcitx5-mozkey.so | `20e139c52e813828b12f31819eaa60089596e1043b0e8dec435bf9d18673799e` |

`.so`の動的exportは`fcitx_addon_factory_instance_mozkey`の1個のみ。NEEDEDは既存systemのFcitx5/Core/Utils/Config・C++/Cランタイム等、toolは既存Qtを使う。これらのsystemライブラリはコピーしない。選択frontendのsource/来歴・BSD/LGPL通知と本文・既存iconを保持するが、配布時の完全な再リンク/辞書ライセンス確認は別途必要。

実際のビルド環境/キャッシュ引数は`P2/run_product_build.py`とlogsに保持。一般的な明示targetとstaging手順は`src/unix/fcitx5/README.md`へ記載した。初回source/dictionary inputのhashは既存Phase 1の正本を参照し、今回それらの取得物・成功証拠を変更していない。

### CI・資源・未検証

軽量CIに、5.1.19以上の開発ファイルが既にある場合だけ専用設定ONの境界試験を追加した。なければNOT EXECUTEDをnotice/summaryへ出す。SDKをaptで追加しない。既存6ターゲットは設定OFFのまま。cache入力hashが変わっても同一OS/archの旧cacheを復元候補にし、Bazelのdigestで再利用を判定する。起動条件・permissions・concurrency・既存テスト/成果物生成は維持した。system Pythonの既存PyYAMLで構文、bash -nで埋込みshell、buildifierとdiffを検査する。actionlintは未導入で実行しない。

共通BUILD/MODULE/IPCとセキュリティ境界の変更を含むため、CI方針上の全6系統確認は必要であり未検証。接続GitHub toolはworkflow起動に対応せず、gh/REST dispatch用credentialも利用できないため、手動起動を実行したとは扱わない。ツール/credentialの新規導入やmainへの反映で回避しない。既存Secure Offline ChecksのRun workflowで作業ブランチを選べる手順はCI運用書にある。通常pushの実際の軽量CI状態は完了報告で示し、ローカルUbuntu 26.04試験とUbuntu 24.04 CIを区別する。

監視したbuild/testの作業領域ピークは約6.3GB（60GiB未満）、新規依存/辞書/モデル取得0。固定参照ソース約124KBとLICENSE本文の取得だけで、新規取得2GiB以内。jobs=2を使用し、元ステージ済み/未ステージ差分と76保護資産のSHA-256一致を確認した。sudo/apt、IME/server/tool起動、既存Hazkey/Fcitx5やシステム設定の変更、2B以降、main統合、PR/rebase/force pushは0。

### A1〜A7・残作業

| 条件 | 現時点 | 判定根拠 |
|---|---|---|
| A1 基点・由来 | 実施 | main/作業/参照元SHA、22採用ファイルの元blob/改変理由/ライセンス、BSD/LGPL本文、環境・辞書由来・成功資産を保持。配布適否の最終判断とは区別 |
| A2 独立性 | 部分実施・未達 | 名前/profile/IPC/ID/export分離とsentinel負試験成功。全起動経路/private-path/TOCTOU/実共存は未完了 |
| A3 ビルド/staging | 部分実施・未達 | 専用server/tool・移植frontendライブラリ・load拒否factoryをビルド/静的検査/staging。入力可能な.soは未完成 |
| A4 callback | 部分実施・未達 | 完全command/timer/取消/連鎖試験は成功。非同期sender/UI全体・live設定・再変換/マクロの全契約は未完了 |
| A5 応答性・安全 | 部分実施・未達 | 新root/終了/実検証済FD候補は局所成立。実KeyEventのconsume/keyup/誤配送防止・救済、非同期session統合、製品終了順序は未証明 |
| A6 既存回帰 | 部分実施・未達 | OFF61/ON79、既存52と実API fixture成功。既定package/限定28全体・全6系統・他OS実行・製品ON/OFFの実表示は未検証 |
| A7 資産/ホスト保護 | 今回範囲で充足 | 元差分/76資産保持、資源予算内、個人データ/設定/IME変更0 |

2A全体を合格にしない。2B移行不可。残りは、(1) 非同期client/sessionとキー消費・keyup/未配送入力の保護/救済を一貫実装する、(2) 製品runtime/AddonManager終了順序と停止I/Oを検証する、(3) 全private-path/起動経路・live設定/再変換/候補寿命を完了する、(4) load拒否factoryを外せるだけの限定統合/全6系統の証拠を揃えること。実IMEの起動許可がない検証は静的/隔離試験と区別して残す。

### 実装コミット・staging・実CIの確認

実装`5290c564b791423a85b5de20a738062bc17f5abe`を`origin/feat/ubuntu-phase2a`へpushし、remote HEAD一致を確認した。`P2/staging-5290c564b/manifest.json`は同じrevision・dirty=false・49ファイルで全hash一致。3 ELFのhashは上表と一致した。元worktree差分/76資産の保護と作業worktree cleanも再確認した。

同SHAのpushで[Lint 43177493495](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43177493495)、[Linux限定 43177493518](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43177493518)、[Zenz 43177493498](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43177493498)はすべてsuccess。Linux限定は約2分で、helper 8/モデル5ケース成功、既定6ターゲット成功（2ターゲットはtest cache利用）。旧module hashのcache `82877dd740cbfc8028baaa158ff4748095e78a67`を復元でき、入力変更分だけを再ビルドした。

ただしUbuntu 24.04にはFcitx5 5.1.19開発ファイルがなく、実API probeと新設の専用設定ON境界試験はログ上**NOT EXECUTED**だった。これらの成功証拠はローカルUbuntu 26.04の実行結果であり、CI stepのsuccessを実API成功へ読み替えていない。全6系統フルCIは引き続き未実行。後続の文書のみコミットを含めた最終remote HEADとCI状態は完了報告で確認する。

## 非同期client/sessionと入力保護の製品側接続（2026-11-13）

**判定：限定ビルド・97ケースと既存実API fixtureは成功。2A全体は未完了。保留入力の安全な復旧/終了時保全、実frontend契約、worker/runtime終了等を未達・未検証として、factoryの常時ロード拒否とEnabled=Falseを維持する。2B移行不可。** 工程ごとのレビュー停止は挟まず、独立して実装・試験可能な部分とstagingを更新した。

### 基点・承認・保護

最新AGENTS.md、PLANS.md、Phase 2計画/結果、A5設計、CI運用、既存C++/Python PoCと前回製品実装を確認した。既存worktree `P2/checkout`（`P2=.local/ubuntu-phase2a`）/`feat/ubuntu-phase2a`、開始HEAD `a823d68e62620d4d47c8e22460704f3a45b92acb`、開始時clean、origin `git@github.com:Minoru-kuma/mozkey_forubuntu_mk.git`で継続。GitHubのmainは`b489fca1561bf12ff6b43205378220163d71c21c`のまま。元worktreeのステージ済み5ファイル・未ステージ差分と、基準76資産のサイズ/SHA-256、既存cacheの存在を照合して保持した。旧stagingも上書きしない。

今回の承認は2A製品側の統合・ビルド・限定試験・staging・文書・作業ブランチへのcommit/pushまで。実IME/server/toolの起動・導入、Hazkey/システム設定変更、sudo/apt、systemd/外部常駐サービス、2B以降、main統合は行わない。A5は通常表示300ms未満の暫定目安、live500ms程度/約1s評価、通常終了のみ400ms以内。100ms/250msは参考値として保持し、数値超過だけで全工程を停止しない。

### 実装と製品境界

| 対象 | 変更・成立した限定範囲 | 残る境界 |
|---|---|---|
| `async_rpc` / `async_session` | IO/Timer/Defer、非ブロッキング送受信、1dispatch64KiB、要求/応答1MiB、absolute operation予算2s。CREATE_SESSION→SET_REQUEST→要求の直列化、UID/PID/session ID検査、再送なし | 実server起動なし。初期化と実運用の互換性・server側session解放は未検証/未実装 |
| `mozc_ipc_client` / pool | 同期ClientFactory依存を削除しper-IC非同期Submit/Cancelへ置換。GetConfig/readinessはcacheのみ | 共通client/IPC/protocolの再設計はしない。既存同期client資産は保持 |
| 接続準備/worker | profile解決・cache mutex/NSS、protobuf key/private path/readlink/UID/PID/exe/版/製品検証をworker上へ集約し、検証済み同一FDをloopへ移譲。取消をdeadlineにも反映 | thread生成/高負荷時の最大dispatch遅延、永久停止とruntime破棄の競合は未証明 |
| `input_pipeline` / `MozcState` | raw key/modifier/release/time/generationをconsume前にjournalへ保存。GET_CONFIG完了まで翻訳を保留。直列送信、unconsumedを一度だけ転送、token/weak lifetime/focus/IME検査。失敗・focus移動・破棄・配送中断では保留 | 実Wayland/X11のkeyup/repeat/compose、満杯時の新旧入力順序、安全な救済と終了時保全は未達 |
| UI/live/callback/再変換 | 完全なmodelを準備してから削除/確定/描画し、作用の間に寿命/focusを再検査。古い候補/page・callback generationを拒否。選択snapshot/cursor/anchor再一致。live flag/delayを各要求へ付与 | 実engine+frontend+serverによる全経路の動作、部分適用後の救済は未検証 |
| `async_config` | 明示されたFcitx設定root配下`conf/mozkey.conf`のみworkerでread/atomic rename。symlink/hardlink/他ownerを拒否、サイズ64KiB、取消でUI callbackを抑止 | 設定保存失敗のUI通知、実filesystem永久停止、rename前後の実障害注入は未検証 |
| 終了/独立性 | focus/切替/unloadは待たず取消。通常loop終了のみrootをsealして取消し最大390ms待機。自動server/browser/tool起動・clipboard fallback、同期GUI toolメニュー起動を無効化 | 390ms後のworkerとC++ static/runtime終了の契約は未証明。実共存試験なし |

journalはprocess内で最大32context、各16frame。配送中frameと不確定outcomeも保存し、中断後に次の応答で上書きしない。明示的なメニューで閲覧できるが、自動再送・自動確定は行わない。**メモリに残すだけでは入力保全の完成条件を満たさない。** 満杯後に新しいキーをpass-throughする場合の順序、process終了後の復旧、明示的な解決/破棄の手段は未完成。dead-key/composeも旧同期経路を引き継げておらず互換性未達。未配送キーを旧欄・別IME・新focusへ無条件に流す方法では解決しない。

製品source/libraryのコンパイルとfixture試験までであり、factory拒否の.soを入力可能な完成addonと報告しない。serverを起動しない方針で接続失敗はfail-closedとなる。DELETE_SESSIONと安全な非同期起動/回収は残作業。loaderの既定コードpinとprocess root所有は、jobが残る状態でruntimeを安全に終了できることの代替証拠ではない。

### 限定試験と測定

既存Phase 1 toolchain/repository・disk cache、隔離HOME/XDG、`--repository_disable_download --config=release_build --jobs=2 --//:linux_mozkey=true`を使用。`P2/run_product_verified.py`/対応logが最終ソースの12ターゲットと`stage_inputs`を実行する。以前のOFF61/ON79と52ケースの成功資産を保持し、今回はONで下記を確認した。cache hitは再実行と区別してBazel logに残す。

| 対象 | ケース | 結果 |
|---|---:|---|
| linux_deadline / client / ipc（従来の52） | 21 / 30 / 1 | 成功（入力digest一致のcache再利用を含む） |
| system_util / process_mutex / ipc_path_manager | 3 / 3 / 5 | 成功 |
| callback_queue / connection_preparation / frontend_boundary | 5 / 5 / 6 | 成功 |
| async_session + RPC | 6 | 初期化/順序、0/250/500/1000ms遅延、異session、完了中破棄、350ms準備中取消、無応答/切断/サイズ超過/取消で成功 |
| input_pipeline | 8 | consume前保存、一度だけの転送とkeyup、focus往復/破棄/遅延応答、満杯、初回設定待ち、RPC失敗、中断/破棄中の不確定結果保護で成功 |
| async_config | 4 | 専用ファイルwrite/read、target symlink・hardlink・parent symlink拒否、開始前取消で成功 |
| 合計 | 97 | 12ターゲット成功 |

新sessionのsocketpair fixtureは実serverではない。`ASYNC_SESSION_METRIC`の測定は、0/250/500/1000ms注入に対し応答0.759/250.785/500.874/1001.09ms、5ms heartbeatの最大間隔5.109/5.126/5.426/5.385ms。全て同じ短時間低負荷runの値であり、実画面のひらがな表示・実live変換、p99/1000要求、高CPU負荷での受入成功を示さない。

`/usr/bin/python3 tests/ubuntu/run_fcitx5_api_probe.py`はインストール済みFcitx5 Core/Utils 5.1.19とg++を使う独立プローブとして再実行し、`FCITX5_API_PROBE PASS`。Instance/IME/実serverは起動しない。`P2/logs/fcitx5-api-product-20261113.log`に保持した。

| 実API fixture | 今回の測定・解釈 |
|---|---|
| 正常 / 250 / live500 / live1000 | 10.043 / 250.109 / 500.170 / 1000.060ms。API応答値であり実製品の表示時間ではない |
| 350ms準備停止 | completion350.465ms、heartbeat最大遅れ0.094ms、69tick。実syscall検証前の有限sleep注入で、filesystem自体を止めた試験ではない |
| root取消/回収 | cancel0.009ms、heartbeat最大遅れ0.453ms、busy拒否/最終回収成立 |
| 通常process終了・350ms/3500ms停止 | 待機349.223msで完了 / 390.157msで未完了として打切り。終了400ms予算の限定測定であり、永久停止の安全回収成功ではない |
| owner destructor join負例 | 340.236ms・heartbeat遅れ340.175msを検出しREJECTED_FOR_PRODUCT。負例の検出成功を製品合格に数えない |

試験作成中、strict protobufの必須preedit fields不足でfixtureが失敗し、必要fieldsを補った。また単一EventLoopをexit後に再execする試験がESTALEとなり、単一run内の段階的timerへ修正した。入力安全条件や時間閾値を緩和して成功扱いしていない。daemon再起動時の最後のbuildはログ上成功したが親の終了code/metrics記録が途切れたため、稼働processがないことを確認して別名の最終runで確定した。

### staging・検査・CI

専用`mozkey_server`/`mozkey_tool`/factory拒否`fcitx5-mozkey.so`と定義・icons・通知・ライセンス・frontend sourceを、作業領域の新規stagingへ配置する。候補`P2/staging-async-candidate-20261113`は60ファイル、`INCOMPLETE_NOT_FOR_IME_LOAD`。ELF64/x86_64、exportが`fcitx_addon_factory_instance_mozkey`だけであること、RPATH/RUNPATHにbuild host pathがないこと、hash/manifestを検査。最終commit後は別ディレクトリへ同じ内容を再stagingし、revision・dirty=falseを確認する。旧成果物は保持し、ホストの`/usr`には配置しない。

buildifier `--mode=check -r src`、`git diff --check`、workflow YAML/埋込shell構文、Python構文、来歴JSONとCI target参照を検査する。actionlint/clang-formatは未導入につき未実行、新規導入なし。StandardPathのdeprecated警告は残る。静的調査したcached getterの利用であり、将来API更新と起動時初期化負荷は別途評価する。

軽量CIの既存Fcitx5 5.1.19+条件内に新規3ターゲット（async_session/input_pipeline/async_config）を追加した。既存trigger・権限・jobs=2・cache方針は保持し、SDKの追加導入・通常pushでの全面辞書/OS buildは行わない。Ubuntu 24.04でSDKがなければAPI/製品試験はNOT EXECUTEDのままであり、jobのsuccessをA5成功へ読み替えない。

**全6系統CIは未実行・未検証。** このセッションには`gh`とGH_TOKEN/GITHUB_TOKENがなく、接続GitHub toolもworkflow読取り/既存runのrerunのみでdispatchを提供しない。認証/権限の回避や新規ツール導入はしない。Secure Offline Checksを対象branchで手動実行する既存経路（`gh workflow run secure-offline.yaml --ref feat/ubuntu-phase2a`、またはActions画面）と同一head_sha成功確認が必要。これはPhase完了条件を免除するものではない。通常pushの実runはpush後に確認し、静的検証と分けて記録する。

### A1〜A7・次への条件

| 条件 | 判定 | 証拠/未達 |
|---|---|---|
| A1 基点・由来 | 実施 | SHA・ライセンス通知・採用manifestを更新、既存資産保持 |
| A2 独立性 | 部分実施・未達 | Mozkey ID/profile/IPC/path、実peer等の隔離負試験。全実行経路・実共存の最終証明なし |
| A3 build/staging | 部分実施・未達 | 専用成果物と無効化staging更新。入力可能addonの安全条件未成立 |
| A4 callback/UI | 部分実施・未達 | 非同期sender、完全command、candidate/live/再変換へ接続・build。実全経路の動作未検証 |
| A5 応答性・入力安全 | 部分実施・未達 | 新session/retention/取消/終了fixture成功。入力救済・終了時保全、実frontend・runtime終了未達/未証明 |
| A6 回帰 | 部分実施・未達 | 97限定ケースと実API fixture成功。全6系統CI、他OS、実表示/IMEは未検証 |
| A7 資源・保護 | 今回の範囲で充足 | jobs=2、取得禁止cache build、workspace約6.1GiB。元差分/76資産・旧staging保持、実IME/個人設定への変更なし |

2Aを完了扱いせず、2Bへは移行しない。次に必要なのは保留入力の救済/終了時保全・満杯時順序・compose/keyup、worker/runtime終了とserver lifecycleの解決、許可された分離環境での製品全経路検証、同一対象SHAの全6系統CI成功。安全性の未証明を数値目標の問題に置き換えず、危険な機能は有効化しない。

### 実装SHA・staging・push後の実CI

実装`ad266957235f2f0395c8a3a145097e9b3bc8e707`を`origin/feat/ubuntu-phase2a`へpushし、`git ls-remote`でHEAD一致を確認した。`P2/staging-ad2669572/manifest.json`は同じrevision、dirty=false、60ファイルで全hashを照合した。最終限定runは終了code0、15.326秒、workspaceピーク6,523,076,608 bytes、RX差分上限3,806,682 bytes（依存取得量そのものではない）。依存取得は禁止したまま、原worktree差分と基準76資産の保持を再確認した。

同じ実装SHAに対し、通常pushの実際のActionsは次の3件がcompleted/success（attempt1）だった。

| workflow | 実行結果 |
|---|---|
| Lint | [success / 43367332537](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43367332537) |
| Linux limited | [success / 43367332709](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43367332709) |
| Zenz runtime lock | [success / 43367332851](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43367332851) |

Linux jobログでは既存6targetが全てcacheによる成功、helper/非同期モデルPoCも成功だった。Fcitx5 5.1.19+ SDKがないため、実APIと新規3targetを含む製品境界試験は実際に**NOT EXECUTED**。新3targetの実行証拠は前述のローカル97ケースであり、CI実行成功ではない。Linux/Windows/macOS/AndroidのフルCIと全6系統成功は引き続き未検証。

この追記は結果記録のみで実装/受入判定を変えない。追記後のHEADでも新規stagingへ再配置し、作業ブランチとの一致、dirty=false、同じ60ファイルhashを確認して報告する。追記commitのCIを実装SHAの結果から類推せず、最終報告で対象を区別する。

## 再開後：終了・復旧・compose・応答副作用の限定実装（2026-11-13〜14）

**判定：承認範囲で実装を再開し、製品buildと15ターゲット138ケースが成功。2Aは未完了、factory常時拒否/Enabled=Falseを維持。** 未達を工程間のレビュー待ちへ置き換えず、独立して進められる実装・試験を継続した。今回も実IME/server/toolの起動・導入、既存IME/システム設定変更、sudo/apt、2B以降、main統合は行わない。

### 基点と保護

既存`P2/checkout` / `feat/ubuntu-phase2a`、開始HEAD `e54d3110f313880b6948c61b332be5ad9c83c89a`、開始時clean。originは既存SSH URLのまま。最新mainはGitHub APIで`b489fca1561bf12ff6b43205378220163d71c21c`を再確認し、正本文書・前回実装と結果を読んだ。原worktreeのステージ済み5ファイル/未ステージ差分のhash、基準76資産のサイズ/hash、既存cacheを照合して保持した。新しいbranch/worktree、stash/reset/rebase/force push/PRは作らない。

### 実装した変更

| 対象 | 今回の実装・確認 | 限界 |
|---|---|---|
| worker所有・通常終了 | Rootが1本のjoinable pthreadを所有。seal後はjob、最終タスク1件、TLS destructorまで含めtryjoin。成功時は実thread回収済み。400msから10msとserialize等の経過時間を引く。予算切れ後は最終保存も取消す | syscall中の永久停止を強制停止できず、未回収時のruntime終了安全性は未証明 |
| 復旧snapshot | private proto、version/size/checksum、0700 directory/0600 file、NOFOLLOW/owner/hardlink拒否、temp/RENAME_NOREPLACE、file/directory fsync。明示save/inspectと通常終了時の最終保存を接続。writer終了後の新processでdecode成功 | 1MiBを超える記録、保存不能、異常終了時の全入力保全、archive一覧/解決/容量管理は未完成 |
| 入力/寿命 | validな既知応答はfocus喪失後もoutcomeとして保護。同期sender/translator中の破棄もweak lifetimeで拒否。古いcallbackで不確定outcomeを上書きしない。実Core KeyEventと製品pipeline/translatorを接続した隔離試験 | queue満杯後の旧新入力順序と、実frontendのend-to-end配送は未証明 |
| compose | prefixを別dequeで保持、完成Unicodeは非同期key_stringへ。一度だけ文字列確定し、最終raw文字だけを誤転送しない。Escapeで明示取消、無効sequenceは保留。prefix/Unicodeもsnapshotへ保存 | 実XCompose table/locale、Wayland/X11と実IMEで未検証 |
| session解放/focus | addon所有の最大32件のCloseQueueが既存IDへDELETE_SESSIONだけを送る。contextのapp callbackを切り、owner終了時はqueue/IOを取消す。空状態のfocus returnでは新sessionへ進める | 取消/上限/失敗時のserver側資源解放、専用server起動・終了所有は未検証/未完成 |
| 応答副作用guard | 再変換拒否/空replacementでは選択を削除しない。snapshot/cursor/anchor、文字単位範囲、frontend capabilityを検査。invalid mode/UTF-8、consumedとresult/deleteの矛盾を保留。古いcallbackの確定/削除/挿入は捨てず保留し、純UIだけskip | 実appでの部分適用後の完全な救済は未検証。入力安全全体の合格ではない |
| callback Space | 無選択時のSPACE要求がunconsumedでも、現在generationでは文字列を一度だけ挿入。raw keyを誤転送しない | 実serverの全callback/macro系列は未検証 |

`mozkey-recovery/`はFcitx PkgConfig root内のMozkey専用subdirectory。snapshotには入力・周辺/選択情報が**平文**で含まれる。入力ログや暗号化保管ではない。今回書いたデータは隔離fixtureの固定文字だけで、実ユーザー入力は読取り/保存していない。future製品ではpassword/sensitive capability時に保存/閲覧を拒否し、surrounding capabilityがなければ旧周辺textを採取しない。新しいsnapshotは旧ファイルを上書きせず、privateな`latest` pointerだけを更新する。破損/更新失敗の既存ファイルも保持する。読取り表示は16KiB/UTF-8境界で制限し、元データを切り詰めない。自動key再送・自動commit・別IME/別欄への自動配送は行わない。

### 限定試験・実測

同じ隔離HOME/XDG、既存Phase 1 toolchain/repository/disk cache、`--repository_disable_download --jobs=2 --config=release_build --//:linux_mozkey=true`を再利用した。再現commandは`P2/run_resume_tests.py`と`P2/logs/resume-product-20261113.log`/metricsに記録。最終runは終了code0、48.692秒、workspace peak6,666,981,376 bytes（約6.21GiB）、RX差分上限251,057 bytes。RXは依存取得量そのものではなく、依存取得は禁止したまま。cold解析/compileとcache再利用を区別する。最後のrunのtestは全て入力digest一致のcache hit、変更した製品境界は再build成功。

| 対象 | 成功数 | 内容 |
|---|---:|---|
| 既存linux_deadline/client/ipc | 21+30+1 | 既存52資産を維持、関連回帰成功 |
| system_util/process_mutex/ipc_path_manager | 3+3+5 | 専用設定ONの関連境界 |
| callback_queue/connection_preparation/frontend_boundary | 5+5+6 | 既存callback、検証済みFD/translator等 |
| async_session | 11 | 初期化/500ms・1s/取消に加えDELETE_SESSION、retired owner保持、500ms解放遅延、addon取消、未作成sessionの非起動 |
| input_pipeline | 19 | consume前保存、keyup/modifier/time順序、focus、既知outcome、破棄/同期callback、compose/取消/失敗、Unicodeとcallback Spaceを一度だけ配送 |
| input_recovery | 11 | private保存・別process読取り、破損/サイズ/権限/上書き拒否、終了最終タスク、予算切れ後の非保存、index失敗、表示上限 |
| frame_translator | 4 | compose prefix/Unicode、modifier/keyup迂回、Escape/無効sequence、invalid UTF-8 |
| async_config | 4 | 既存の専用設定ファイル・symlink/hardlink拒否・取消の回帰 |
| response_guard | 10 | 再変換拒否、Unicode選択両方向、text/cursor/anchor変化、空replacement、範囲overflow、capability、mode/result整合、古い副作用 |
| 合計 | 138 | 15ターゲット成功。fixture入口1 skipは親からの子process起動で別途実行されるもの |

復旧のfixtureは同じtest binaryをposix_spawnする。writerが通常終了した後、別readerがファイルを読んでdecodeする。製品IME/serverの起動ではない。childのBazel premature-exit/XML環境を引き継がないようにし、親test結果との干渉を除いた。実Core試験もInputContextManager/KeyEvent/forwardKey/commitStringをsynthetic frontendへ接続するもので、Instance/addon/実appは起動しない。

| snapshot終了fixture | 最新logの待機 | 結果 |
|---|---:|---|
| 350ms準備後に保存 | 350.324ms | joined=1、durable=1。別readerで内容確認 |
| 3500ms準備停止 | 390.060ms | joined=0、durable=0、未回収/未保存と判定 |
| 10ms予算切れ後もfixtureを生存 | 10.059ms | 後で準備が完了してもsnapshotを新規保存しない。後続joinは可能 |
| index更新拒否 | 349.741ms | joined=1、durable=0。snapshot本体と旧indexを保持し、成功へ読み替えない |

3500msは永久停止の有限モデルで、実kernel/filesystemをD状態へ入れた試験ではない。診断assertのscheduler余裕を400ms合格基準へ読み替えず、実測と未検証を残す。full Fcitx processの終了総時間は未測定。

`tests/ubuntu/run_fcitx5_api_probe.py`も最終worker sourceで成功（`P2/logs/fcitx5-api-resume-final-source-20261113.log`）。thread/TLS両方の350ms・3500msを追加した。通常job350msは349.374msでjoin/TLS完了、TLSだけ350ms停止は350.596msで完了。3500ms job/TLSは390.109/390.058msで未回収を返す。0ms jobの取消・idle終了は1.066ms。既存の所有/FD/peer/API/loop試験もPASS。旧100/250msは参考値、ひらがな表示300ms・実live500ms/約1sの受入成功は未検証。

応答guard追加の初回コマンドは自動承認レビューの時間切れで**実行前に拒否**された。状態確認後、workspace内編集と既存runnerによる限定検証を分けて1回再試行し成功した。危険性が理由の拒否ではなく、権限の回避・新しいtool導入はしていない。

### staging・CI・残る境界

`stage_inputs`の専用server/tool、factory拒否.soをbuildし、staging scriptはprivate `.proto`も同梱するよう拡張した。新しいstagingだけを作り、旧60ファイル等を保持する。ELF64/x86_64、単一factory export、host RPATH不在、manifest/hashを検査する。実行時パスは`/usr/lib/mozkey`のままで、stagingをPATH/実行経路へ混ぜない。

軽量CIの既存SDK条件へinput_recovery/frame_translator/response_guardを追加した。trigger/permissions/concurrency/cache方針は不変、SDKの追加導入なし。Ubuntu 24.04のSDK不足時は実API/製品境界がNOT EXECUTEDであることを維持する。buildifier check、YAML/埋込shell/Python構文、git diff --check、来歴manifestと参照targetを検査。未導入actionlint/clang-formatを追加取得しない。StandardPath deprecated警告は残る。

全6系統CIはこのセッションの`gh`/token/dispatch tool不足で未実行・未検証。認証の回避・別branch作成・main変更で代用しない。通常pushの実CI結果はpush後に対象SHAで別途照合し記録する。

| 条件 | 現在 | 残件 |
|---|---|---|
| A1 由来 | 実施 | 固定SHA/通知/来歴更新、元資産保持 |
| A2 独立性 | 部分実施 | 専用ID/profile/IPC/実行pathを保持。実共存・起動所有の最終証拠なし |
| A3 build/staging | 部分実施 | 専用成果物と導入禁止staging更新。入力可能addonではない |
| A4 callback/UI | 部分実施 | compose/再変換/副作用guard/Spaceを接続・限定検証。実macro/UI全経路未検証 |
| A5 応答性・入力安全 | 未達 | finite終了保存/join成立。満杯時入力順序、永久I/O/保存不能/部分適用後の完全復旧は未解決 |
| A6 回帰 | 部分実施 | 138成功、実API fixture成功。全6系統/実IME/他OS未検証 |
| A7 資源/保護 | 今回範囲で充足 | jobs=2、60GiB/新規取得2GiB以内、元差分/76資産・旧staging保持、ホスト設定変更0 |

factoryを外す条件は揃っていない。とくにqueue満杯で新キーが先にpass-throughし得る現行動作、保存に失敗したままのprocess終了、永久停止したworkerとruntime破棄、archiveの解決/容量管理、専用server非同期起動/終了所有が残る。安全性を省略せず無効のままにする。2A完了扱いと2B移行は行わず、承認済み実装の進捗・未達・実行禁止の検証を区別する。


### 再開実装のGit反映・実CI・staging

実装`14d73f127525557c5e341fdf4116f82fe024a9f9`を`origin/feat/ubuntu-phase2a`へ通常pushし、`git ls-remote`で一致を確認した。`P2/staging-14d73f127`はrevision一致/dirty=false/70ファイルで全hashを再照合。ELF/export/RPATH検査も成功。既存stagingと元差分/76資産を保持した。

同じSHAの通常pushは[Lint 43541197759](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43541197759)、[Linux limited 43541197749](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43541197749)、[Zenz 43541197753](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43541197753)が全てcompleted/success。Linuxの実job logではSDK不足により実APIと製品境界がNOT EXECUTED、既存6ターゲットは成功だった。138ケースと実APIの証拠はローカル隔離環境であり、CIで同じ試験を実行したとは扱わない。フル6系統は未実行・未検証のまま。

この追記は検証結果のみ。最終報告では追記HEADのpush/remote一致と、そのHEADに対応する新規staging/CI状態を確認し、上記実装SHAの成功から類推しない。


## 2026-11-14 継続実装：入力応答・keyup・snapshotの安全性修正

再開基点は`6865199fa58952609aab6dd582f49ab906bab22a`、同じ`feat/ubuntu-phase2a`を使用。最新mainをGitHub APIで再照会し`b489fca1561bf12ff6b43205378220163d71c21c`を確認。開始時の当worktreeはclean。元worktreeのステージ済み/未ステージ差分hash、Phase 1/2Aの76資産hashとcache存在を再確認し全て保持した（`P2/logs/resume-protection-20261114.json`）。

### 変更と安全契約

| 箇所 | 実装・検証範囲 |
|---|---|
| InputPipeline / AsyncSession | frontend/app callbackが戻る前に次要求を予約しない。再入中の入力追加入力、保留、所有者破棄、Cancel/Closeを区別。lifetimeと取消generationを確認し、二重予約/適用中journalの上書きを防止 |
| 物理キー対応 | 同一activation内のraw押下転送を最大256種類保持。消費済みkeydown/compose Unicode置換の孤立keyupを抑止。転送済みmodifierのkeyupをserver consumedに関係なく転送。反復とhardware code一致、activation前の不明releaseを検証 |
| InputRecovery | 3箇所のframeのcompose/文字列/selection/request制限をEncodeとDecodeで整合。frame/outcomeごとの集約上限確認。成功保存だがDecode不能となる経路を閉じ、失敗時は元入力と出力bytesを保持 |
| 保留通知 | suspended判定をEnsurePipelineより先に置き、到達不能だった通知を修正。自動focus/打鍵通知は本文を含めず、全context本文の表示は明示inspectだけ。非focus/他IME/password/sensitive表示を拒否 |

### 限定検証

`P2/run_delivery_tests_20261114.py`初回は新しい3再入試験が`EventLoopException: Stale file handle`で失敗した。sd-event backendをexit後に再execした試験方法が原因で、成功として記録しない。SDK公開EventLoopInterfaceを用いる有界Defer schedulerの故障注入へ修正し、`P2/run_delivery_v2_20261114.py`で15ターゲット成功（34.962秒、RX上限155,849 bytes、workspace peak 6,820,241,408 bytes）。

続いて押下対応を追加した`P2/run_key_ledger_20261114.py`は製品`stage_inputs`と15ターゲット全成功（68.495秒、RX上限313,399 bytes、peak 6,823,591,936 bytes）。成功151ケース、fixture子プロセス入口1件の意図したskip。前回の138成功から再入3、session2、codec3、keyup/反復/実Core modifier5を追加した。旧52ケースを含むlinux_deadline21 + client30 + ipc1の資産・成功を保持。取得禁止・jobs=2・既存repository/disk cache・隔離HOME/XDGを継続した。

再入3ケースは制御scheduler上の故障注入であり、実frontendやsd-eventのnested execの成功とは扱わない。キー/keyup/modifier/composeの通常Core fixtureは実SDKを使用。実Wayland/X11、各app、localeの実XCompose、製品IME/serverの動作と表示時間は未検証。sourceの3箇所のKeyStates初期化警告を修正し、通知修正を含む最終ソースを`P2/run_input_safety_final_20261114.py`で確認した。製品buildと15ターゲット成功（46.254秒、RX上限218,745 bytes、peak 6,823,682,048 bytes）。この最終確認でテストは全て入力digestに対応したcache再利用で、新規実行とは区別する。追加ケースの実行証拠は前段のlog。既存のStandardPath deprecationは残る。

今回の新規変更はLinux専用Fcitx5実装と関連文書に限定し、共通client/protocol/IPCの機能変更、依存取得、実IME/server/tool起動、Hazkey/システム変更、2B以降/main統合は行わない。新規snapshot形式versionの変更・旧snapshotの削除や自動再送も行わない。

### 継続課題

A1の由来・保護とA7の資源条件を維持。A2/A3/A4/A6は専用経路・build・限定fixtureの部分実施、A5は未達。queue満杯時の順序/救済、保存不能/永久I/O時の保全とruntime終了、archiveの明示的解決/容量管理、専用serverの非同期起動・終了所有は未解決。実frontend/実serverと全6系統CIも未検証。factory常時拒否・Enabled=False、2A未完了・2B移行不可を維持し、承認範囲の独立した修正・検証を継続する。


### 2026-11-14 worker/runtime追加検証と先行push確認

入力安全性の先行修正は`47228542d2db0351947fe22b9a794495ef90afaf`としてorigin/feat/ubuntu-phase2aへpushし、git ls-remoteで一致を確認。cleanな同SHAから`P2/staging-47228542d`を作成、70ファイル・INCOMPLETE_NOT_FOR_IME_LOAD、既存stagingを保持した。実際の通常pushは[Lint 43546024038](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43546024038)、[Linux limited 43546024015](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43546024015)、[Zenz 43546024003](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/43546024003)が全てcompleted/success。同SHAのフル6系統成功ではない。

停止せず、取得済みSystemUtil/IPCPathManager/protobuf 34.1/Abseilのglobal寿命を静的調査した。profile cache/mutex/map/log sink集合はNoDestructor、protobuf ShutdownDataはheap常駐で明示shutdown時のみ破棄される。元の「runtime破棄と競合し得る」は未証明リスクとして保持するが、これらが必ず通常終了で自動破棄されるとの事実は確認していない。

`//unix/fcitx5:worker_runtime_test`を追加し、軽量CIの既存SDK条件に含めた。実IME/serverを起動せず、同じfixture子プロセスのC++ static destructor中に遅延workerを復帰させ、実profile/key/peer/実exe/版検証、返却FD閉鎖、sealed受付を確認した。2親ケース成功、通常実行時の子入口1 skip。既存151成功と合わせ153成功・入口2 skip。350/3500msの両方でlate_join=1、validated_fd=1、fd_closed=1、sealed=1。390ms枠のbounded_joinは350msで1、3500msで0。後者は試験だけ終了destructorを延長してlate returnを観察し、400ms受入成功に読み替えない。

`P2/run_worker_runtime_final_20261114.py`の製品build+16ターゲット成功、23.242秒、RX上限861,061 bytes、peak 6,871,781,376 bytes。新targetは実行、他15targetは対応入力digestのcacheを再利用。buildifier check・YAML/埋込shell構文・diff --check成功、actionlint未導入。実Fcitx全体の破棄順、NSS cold path/永久I/O停止/実frontendは未検証。A5と2Aを合格にせずfactory常時拒否を維持し、独立性・終了・入力保護の残件を継続する。


### 2026-11-14 専用profile初期化・mutex/key保護と軽量CI拡張

追加調査で、従来ProcessMutexがfcntl lock前にpathnameのchmod/O_TRUNCを行い、lock失敗でも既存key内容を壊し得ること、同inodeの読取りFDを閉じるとPOSIX process lockが解除されること、close後unlinkが次ownerのinodeを消し得ることを確認した。Linux Mozkey設定ONに限定して以下を修正した。

- `base/mozkey_profile.{h,cc}`：全componentのNOFOLLOWと最終directoryの本人所有/0700を検証。leafだけを作成し、相対/曖昧/NUL入りpath、symlink、公開権限を変更せず拒否する。
- `SystemUtil`：初回のprofile作成を同helperへ接続し、失敗時は空を返す。server/toolはInitMozc前に空を拒否し、logやprofile-relative fileのcwd fallbackを防ぐ。実server/toolの起動はせず、コンパイルとcomponent試験まで。
- `ProcessMutex`：0600・本人所有regular・nlink=1のfileをNOFOLLOW/NONBLOCK/CLOEXECで開き、OFD lock取得後にだけtruncate/writeする。読取りFDのcloseでlockを失わず、unlockはinodeを残す。旧0400・symlink/hardlink/FIFO/public fileは変更せず失敗。設定OFFの従来経路は維持する。
- staging/通知：local BSD-3-Clauseの著作権表示をTHIRD_PARTY_NOTICESへ追加し、Linux helperのsourceもstagingへ含める。factory拒否とEnabled=Falseは維持。

helperの7ケース、SystemUtilの1追加、mutexの4追加により、専用設定ONは17ターゲット165成功・fixture入口2 skip。実process間のlock競合で既存sentinelが不変、自己読取りFDを閉じてもlock継続、unlock後も同inode、他製品相当のsymlink先のmode/content不変を確認した。異なるUID所有の実fileや、同UIDによる能動的directory差替え、全辞書/設定のFD相対化、実server/IMEは未検証である。

初回はtest用status macro不足、その後はnamespace衝突でcompile失敗したため修正した。`run_private_profile_v2_20261114.py`は17テスト全成功だがtoolのSystemUtil include不足で製品build失敗となり、全体成功とは扱わない。includeを修正した`P2/run_private_profile_final_20261114.py`は製品stage_inputsと17ターゲット全成功（29.266秒、RX上限187,535 bytes、peak 6,967,713,792 bytes）。新規mutexケースは実行、他16ターゲットは同入力のcache。前段の17ターゲット実行結果も保持する。

共通profile初期化の変更によりBazelが一部の生成tool、辞書dataset、server/Qt toolの依存buildを再実行した。新規辞書/モデル入力の取得や切替はなく、再生成datasetのSHA-256は旧stagingと一致（`cb6dd997820abe119a91403f64f07cd40c2de5d0cf70403349e21def8f8dd316`）。既存成果物・cacheを削除して再構築したものではない。全runをjobs=2、repository取得禁止で実施しworkspaceは7GiB未満、新規取得2GiBの制限内。

`P2/run_private_profile_off_v2_20261114.py`で専用設定OFFの既存6ターゲット61ケース成功（29.293秒、RX上限253,418 bytes）。構成別のxml集計を`resume-private-profile-off-20261114-test-summary.json`へ保存し、ON stagingに戻す確認と区別する。Windows/macOS/AndroidフルCIは実行していない。

軽量CIは既存OFF6を維持し、SDK不要のON5（mozkey_profile/system_util/process_mutex/ipc_path_manager/worker_runtime）を追加した。XDG_CONFIG_HOMEはrunner一時領域に限定。SDKがある場合だけ別のFcitx5境界9ターゲットを実行する。SDKなしでも新しいprofile/lock/worker試験は省略しない。Bazel cqueryで当該5ターゲットの依存2523 labelにFcitx5 repository・辞書dataset・server/packageを含まないことを確認（`resume-private-profile-graph-v2-20261114-summary.json`）。

この依存解析のescalated実行は自動承認レビューのtimeoutで拒否され、危険と判定されたものではない。通常sandboxの初回はBazel自身のnetwork profilerが解析前にNullPointerExceptionとなったため、ローカルの解析コマンドだけ`--experimental_collect_system_network_usage=false`とし、sandbox内で再実行して成功した（7.328秒）。CI/製品の設定やシステムnetwork設定を変更せず、新規tool導入もない。

新しいworkflowのYAML/埋込shell、staging Python AST、buildifier、diff --checkを確認。元worktreeの差分hashと76資産hash/cache存在は全一致（`resume-private-profile-protection-20261114.json`）。actionlint/clang-formatは未導入で未実行。実API SDK不足時のnoticeと、実際のGitHub CI結果は区別してpush後に確認する。profile/mutexの共通コード変更により同一SHAの全6系統フルCIが必要だが、dispatch tool/gh/token不足で未実行・未検証のままである。

A1の来歴/通知とA7の保護/資源制限を維持し、A2のprivate profile/keyを追加検証した。A3の製品buildと導入禁止staging、A4の限定UI/API、A6の限定回帰は部分実施。A5はqueue満杯時の順序、保留入力の救済/終了保全、専用serverの非同期起動・終了所有等が未達。factory常時拒否・2A未完了・2B移行不可を維持し、工程間レビューでは停止せず次の独立実装へ継続する。

ON staging構成への復元確認は`P2/run_private_profile_staging_20261114.py`で成功（13.756秒、RX上限58,728 bytes、全17テストは対応cacheを再利用）。ON165成功・入口2 skip、OFF61成功の構成別集計を各JSONへ分離して保存した。元資産の照合後も、実IME/実server起動と次Phaseへの進行は行っていない。


## 2026-11-16継続：専用子のpidfd所有と独立回収

再開基点は`a472ff2d915e5c879b4d51c24c40a41fea24c89a`、既存`feat/ubuntu-phase2a`を継続。mainをGitHub APIで再確認し`b489fca1561bf12ff6b43205378220163d71c21c`。開始時は前回作業からの未追跡`src/base/owned_child.{h,cc}`だけがあり、それを保持して仕上げた。元worktreeのステージ済み/未ステージ差分hash、76資産hashとcache存在は全一致（`P2/logs/resume-owned-child-protection-20261116.json`）。実IME/server/toolの起動・導入、Hazkey/システム設定、sudo/apt、次Phase、main統合は行わない。

前回SHAのGitHub ActionsはLint `43556106282`、Linux limited `43556106399`、Zenz `43556106257`の3系統が成功した。これは今回変更の成功へ流用しない。全6系統は引き続き未実行・未検証。

### 実装と境界

- Linux x86_64・専用設定ONだけの`//base:owned_child`を追加。標準glibc pidfd_spawn、検査済み画像FDからのexec、private `.launch.lock`のOFD lease継承でprocess root間の重複起動を拒否する。環境は明示allowlistだけ、stdin/out/errはdevnull、child FD3/4以外の余分なFDはclosefrom。独自fork/child内C++起動処理、PATH/他製品fallback、PID番号でのsignal送信は使わない。
- process rootはjoinable native supervisorを1本所有する。準備workerが止まっていても、取消flag/eventfdを受けて所有pidfdだけをTERM/KILLし、waitid(P_PIDFD,WNOHANG)で回収する。wrapper破棄は待機しない。SIGCHLD handler/subreaperを製品で変更せず、他のreaperによるECHILDを自分の回収成功と記録しない。
- 管理要求の送信は、既に製品/profile/実行画像/版を検査した接続に限定する契約。UID/PID/prefixに加えSO_PEERPIDFDと生存中の所有pidfdをpidfs device/inodeで照合し、再接続時も照合する。PID再利用で別peerへ送らない。kernelに識別機能がなければ管理要求を拒否し、PID番号だけへのfallbackは行わない。通常grace300ms→TERM→50ms→KILLは所有子にだけ適用。
- 専用server入口はInitMozc/profile/logより先にbootstrap引数・parent・PDEATHSIG・検査済み画像inode・継承lease/OFD所有を検証する。成功した所有起動引数を通常flags parserへ渡す前に除去する。普通の起動は従来のprivate profile guardを維持。frontendからの自動Spawn/終了scopeは未接続。
- addonにELF NODELETEを付与し、staging時の必須検査とmanifestへ追加した。新しいLinux helper sourceも同梱する。factory常時拒否とEnabled=Falseは維持し、実AddonManagerのunload成功とは扱わない。

通常終了の合計390msはchildと準備workerの残予算を共有する設計。**creatorである準備workerを先に終了するとPDEATHSIGで子が即時終了するため、gracefulな子終了を完了/打切りした後で準備workerをsealする順序が必要**。focus/IME切替には待機を使わない。pidfd_spawn自体がexec I/Oで永久停止する場合、UIは待たず予約/leaseで増殖を防ぐが、API復帰前のpidfd移譲と完全回収は未証明。D-state、bootstrap前の親死亡、実serverの保存/終了は未検証であり、A5/400ms合格にしない。

### 隔離検証

`/usr/bin/python3 tests/ubuntu/run_owned_child_probe.py`はinstalled g++/glibcだけを使い、合成ELFと実PreparationWorker/OwnedChildを逐次コンパイルする。Fcitx5 Instance、実IME/server、DBus、辞書、モデル、追加toolを起動/取得しない。通常、起動350ms、起動前取消350ms、TERM無視、graceful、shutdown無応答＋TERM無視、別peer拒否、PID番号偽装peer拒否、SO_PEERPIDFD未対応注入、同root二重起動、LD_PRELOAD拒否、symlink画像拒否、public画像拒否、wrapper破棄、SIGCHLD自動回収、準備worker3500ms保持、別rootのlease競合とowner cleanup、親死亡後の回収の19シナリオが成功した（`P2/logs/owned-child-probe-20261116-v10.log`、集計`resume-owned-child-probe-20261116-summary.json`）。

PID番号偽装と未対応注入はprobeだけのlink-time getsockopt wrapであり、製品に注入コードは入らない。親死亡試験では一時Python driverだけをsubreaperにし、所有孫のpidfdでSIGKILL終端とwaitid回収を観測した。Fcitx5のsubreaper設定を変える案ではない。SIGCHLD自動回収ではowned_reap=0を要求し、自分が回収したとの誤報を防ぐ。

| 測定 | 実測（v10、参考） | 限界 |
|---|---:|---|
| 準備job受付 | 80〜168µs | cold startの単一実測。実Fcitx dispatch/表示時間ではない |
| 通常取消→回収 | 約1.1ms | 合成ELFの正常signal応答 |
| TERM無視 | 約51.4ms | pidfd KILLによる回収 |
| shutdown無応答＋TERM無視 | 約354.9ms | 合成管理要求。実serverの正常終了400msの証明ではない |
| worker3500ms停止中の取消→回収 | 約51.7ms | 回収時にPreparationWorker::Busy=true。worker復帰を待たず回収した |
| 起動前350ms取消 | 子を生成せず終了 | 有限sleep注入であり実exec/filesystem永久停止の代替証明ではない |

1ms刻みのtest harness pumpは実Fcitx5 EventLoopではない。3500ms注入試験はworkerの復帰を試験の都合で待った後にbounded joinするため、process全体が400msで終了したと解釈しない。旧100ms/250msは引き続き参考値、打鍵300ms/live500ms〜約1sの実表示は未測定。

初回はglibc pidfd headerのC linkageでリンク失敗し、extern Cで宣言を包んで修正した。次の失敗は試験用ELFがumaskによってgroup writableだったため、実行画像検査が拒否したもの。fixtureだけを0700にし製品の拒否基準は維持した。中間成功v4〜v9と最終v10を区別してlogを保持する。

### ビルド・軽量CI・残件

最終`P2/run_owned_child_build_v2_20261116.py`で製品stage_inputsとowned_child libraryが成功。既存17テストはすべて対応入力digestのcacheを再利用し、165成功・fixture入口2 skipの既存証拠を保持した。今回再実行したと報告しない。23.934秒、RX上限178,210 bytes、workspace peak 7,044,956,160 bytes。前段buildも成功41.395秒、RX上限245,979 bytes。jobs=2・取得禁止・隔離HOME/XDG・既存repository/disk cacheを維持。新しい全件回帰や辞書/モデル取得はしない。OFF61の前回証拠は保持、今回のOFF再実行と区別する。

軽量Linux workflowは合成子probeを毎回実行する。SDK/辞書/server/package不要、installed g++/glibcだけを用い新規依存取得はしない。SO_PEERPIDFD/pidfs未対応kernelでは管理要求は未実行noticeを出し拒否経路だけを確認する。Ubuntu 24.04 CIを26.04実入力の合格へ流用しない。buildifier、YAML/Python/埋込shell構文、diff --checkを実施。actionlint/clang-formatは未導入・未実行。全6系統CIはdispatch tool/gh/token不足により未実行・未検証のまま。

A1来歴/通知とA7の保護・資源条件を維持。A2/A3/A4/A6は部分実施、A5は未達。専用serverの自動起動scopeと実接続準備への統合、既存server/foreign key時の安全なfail-closed判別、終了時の順序/残予算接続、queue満杯時の入力順序・保留入力救済/終了保全、実frontend/実server、全6系統CIが残る。factoryを有効化せず2A未完了・2B移行不可を維持し、承認済み独立作業を継続する。最終commitの新規導入禁止stagingは`P2/staging-<SHA先頭9桁>`へ作り、manifestのrevision/dirty=false/NODELETE/exportを確認する。旧stagingは保持する。


## 2026-11-16継続：最終jobと子の終了順序

前段`78fd820a4dcd18e22544146a201e5306b3a8fe90`を同じ作業ブランチへcommit/pushし、ls-remoteと一致した。新規導入禁止staging `P2/staging-78fd820a4`は75ファイル、revision一致・dirty=false・NODELETE・限定export・dataset hash不変を確認した。前段SHAのGitHub CIはLint `43801253335`、Linux limited `43801253344`、Zenz `43801253380`が成功。新しい合成子probe stepの成功もjobs APIで確認した。SDK不足をnoticeで返すstepについては、step成功だけで実API実行済みへ読み替えない。

`SetFinalJob`の受付seal直後にcreatorの準備workerが終了すると、子のPDEATHSIGでgraceful処理が中断される。この接続条件を、final jobより先に取得する単一RAII `ExitHold`で実装した。native workerは受付seal後もfinal jobを実行し、その後guard解放まではthread終了を保留する。追加thread/job再受付は行わない。既存のhold無しの終了契約は維持する。

製品exit callbackではguardがあれば最終snapshotを先にqueueしてchild終了と並行し、childの完了/予算切れ後にguardを解放して準備workerを回収する。guard取得失敗時はchild処理の後へsnapshot登録を遅らせ、creatorを先にsealしない。待機は通常process終了だけ、child/worker/TLSの合計で390msの残予算を共有する。未回収・保存不能は未達として保持する。

`owned-child-exit-order-20261116-initial.log`の合成21シナリオが成功。追加の負例exit-no-holdは約2.2msでcreatorが先行終了し、graceful marker無し。正例exit-holdは最終job完了後もcreatorが生存し、子の150ms graceful処理markerが残り、約153.7msで両方を回収した。これは順序を逆にすると期待したgraceful処理を失うことの故障注入であり、実Fcitx/実serverの通常終了400msを証明したものではない。

`P2/run_child_exit_order_build_20261116.py`で製品stage_inputsと17限定テスト成功。165成功・fixture入口2 skip、変更入力に応じて8ターゲットを実行し9ターゲットはcache再利用。109.380秒、RX上限1,032,678 bytes、workspace peak 7,092,113,408 bytes。jobs=2・取得禁止・既存cacheを維持した。新しい100ms/250ms閾値は導入せず、数値超過だけで独立工程を停止しない。

専用serverの自動起動scope/既存keyとの境界、入力満杯時の順序/救済、永久I/Oとruntime終了、実frontend/実server・全6系統CIは引き続き未達・未検証。factory常時拒否、2A未完了・2B移行不可を維持して承認済み作業を継続する。

実SDKの既存`run_fcitx5_api_probe.py`も再実行し、Fcitx5 5.1.19でFCITX5_API_PROBE PASS（`P2/logs/fcitx5-api-child-exit-order-20261116.log`）。合成応答10/250/500/1000msでevent loop継続、live-500時のheartbeat最大遅延2.219ms、live-1000時0.531ms。350msをdeferで同期待機する負例のlagは350.038ms。3500ms worker停止では終了待ち約390.1ms・未回収を確認し、合格へ読み替えない。実製品IME/Instance/serverは起動せず、合成frontendと実ライブラリAPIに限定する。元差分/76資産/cache保持、buildifierとPython/YAML/diff検査も確認した。


## 2026-11-16継続：所有scopeをclient/sessionへ接続

再開基点`42c5a0ce7cd4c206808218f1ba449682a03ef540`は作業ブランチへpush済み、リモートHEAD一致。75ファイルの`P2/staging-42c5a0ce7`はdirty=false・NODELETE・限定exportを確認した。該当SHAのLint `43802914767`、Linux limited `43802914836`、Zenz `43802914784`は成功。今回の変更へ旧CI成功を流用しない。

`ServerOwner`をengineが一つ所有し、client/pool/AsyncSessionへ同じ値だけの準備jobを渡す。IC/要求の取消でserverを終了させず、addon破棄/実終了のscope取消で所有子だけをnative supervisorへ回収させる。jobはheap state/endpoint/取消flagだけを持ち、addon/IC/loop/借用FDをcaptureしない。wrapper公開前の取消にもeventfd wakeを送る。FDはRAIIで保護し、full profile/key/UID/PID/executable/protocol/product検証を終えた同じnonblocking/CLOEXEC FDだけを移譲する。

新規起動はkey無し・まだ検証済FDを渡したことがない場合に一度だけ。子の入口でもO_EXCLで`.session.ipc`を予約し、親の不存在確認とexec間に作成された通常file/symlinkを上書きしない。既存の検証済peerは所有権を奪わず、scope取消でも終了しない。不正/古いkeyは修復/削除/再起動しない。設定保存用jobはallow_launch=false。接続後のpeer/key喪失をcleanupや次要求の起動許可へ変換しない。

予約後の失敗や所有server終了後にはempty/古いkeyが残り、現実装は自動再利用しない。これは安全側の部分実装で、再起動/失敗後復旧を完了したとは報告しない。既存資産を削除して起動できたことにしない。factory常時拒否・Enabled=Falseを維持する。

### 限定試験

合成ELF probeは新規予約成功・既存key拒否・symlink先不変の3ケースを追加して24シナリオ成功（`P2/logs/owned-child-fresh-key-20261116-initial.log`）。実IME/serverを使わず、既存key/sentinelの内容・0600権限・symlinkが保持されることを確認した。

新しいprotocol fixtureはMozcServer/SessionServer/辞書/IMEを含まず、実profile/key protobuf、private OFD lock、抽象socket、UID/PID/実行画像/版の検証を通す最小ELF。SDK不要のserver_owner_testで以下11ケースを実行した：fresh FD移譲と所有子取消、350ms準備中のscope取消、addon owner破棄後のjob、不正key保護、symlink先のmode/content保護、取消済ownerの起動拒否、IC要求取消後の同じ所有server利用、検証済既存peerの非adopt/非停止、validだが古いkeyの保持、管理保存からの起動禁止、接続済peerがkeyを削除した後の暗黙起動禁止。独立fixtureもbirth pidfdで所有/回収し、PID番号へsignalを送らない。

実Fcitx5 EventLoopを使う追加1ケースは、350msの合成起動遅延中もheartbeatを71回処理し、約360.5msで初期応答、callback2回、CREATE_SESSION→SET_REQUEST→GET_CONFIG→SEND_KEYを各一回記録した。これは初期化＋合成要求の値であり、実frontend/実serverのひらがな表示300ms達成ではない。実Instance/IMEは起動しない。

`P2/run_server_owner_no_restart_20261116.py`で製品stage_inputsと18ターゲット177成功・fixture入口2 skip。変更したserver_owner/async_sessionの2ターゲットを実行し16ターゲットは対応cache再利用。63.572秒、RX上限10,721,495 bytes、workspace peak 7,208,701,952 bytes。jobs=2・取得禁止・隔離HOME/XDGと既存cacheを維持した。前段の初回scope6ケース、peer/管理/cleanup追加確認もそれぞれlogを保持し、最終成功と区別する。OFF61の前回成功資産と旧52ケースを保持し、今回のOFF再実行とは扱わない。

軽量CIへSDK不要のserver_owner_testを追加してON6ターゲットとした。cqueryの2544 labelにFcitx5 SDK、辞書dataset、製品server/package依存を含まないことを確認（`resume-server-owner-graph-20261116-summary.json`、16.243秒）。集計scriptは非空label集合を要求する。新しい実EventLoopケースはSDKがある場合の既存async_session_testに含め、SDK不足noticeで返る場合は未実行扱いを維持する。

A1/A7は来歴/通知・資源/既存資産保護を維持し、A2/A3/A4/A6は部分実施を拡張。A5は停止後keyの安全な再利用、満杯時の入力順序/保留救済/終了保全、永久I/O/依存runtime、実frontend/実serverと全6系統CIが未達・未検証。2A未完了・2B移行不可のまま、承認済み独立作業を継続する。新規stagingは最終commit SHAに対応した別ディレクトリへ作り、旧資産を上書きしない。

FD属性検査ではfcntl自体の成功も明示確認し、最終`run_server_owner_fd_check_20261116.py`で製品build/18ターゲット成功（26.955秒、RX上限6,299,203 bytes、peak 7,206,195,200 bytes）。変更したowner testだけを実行し他は対応cacheを利用。元worktree差分/76資産/cacheを再照合し保持、buildifier・Python/YAML/埋込shell・diff検査を確認。actionlint/clang-formatは未導入・未実行。


## 2026-11-17再開：所有scope反映とhardlink keyの誤接続拒否

休止時のステージ済み24ファイルを保持し、static検査・元差分/76資産/cache再照合後に`9cc38ab27eb170b25ed10c6f5348c8f495493075`へcommitした。既存`feat/ubuntu-phase2a`へpushしls-remote一致、導入禁止`P2/staging-9cc38ab27`は79ファイル・dirty=false・NODELETE・限定export・dataset hash不変。最初のpushは自動承認審査のtimeoutで未実行となり、実行環境で許された一度のSHA明示再試行で成功した。main操作/force/認証回避は行わない。最新mainは`b489fca1561bf12ff6b43205378220163d71c21c`のまま。

当該SHAのLint `44000657268`、Linux limited `44000657263`、Zenz `44000657351`が成功。job logも読み、合成子probe PASSとSDK不要のserver_owner_test実行成功を確認した。Fcitx5 5.1.19 SDK不足により実API/SDK境界9ターゲットはNOT EXECUTEDで、成功stepを実API成功へ読み替えない。ローカル177ケースと実EventLoopの証拠とは分離する。

追加レビューで、deadlineのkey readerがprivate属性は確認するがhardlink数を確認していないことを特定。通常file書込み側の単一link契約に対して不足があった。別のprivate profileへkeyをhardlinkし、同じ合成ELFのUID/PID/実行path/版が有効なケースを追加すると、拒否すべき接続FD 5が返り試験が失敗した（`resume-hardlink-red-20261117.log`）。実server/IME・実入力は使わず、元peerはfixtureのbirth pidfdで所有/回収する。

`src/ipc/linux_deadline.cc`のfile fstatで`st_nlink == 1`を要求し、読取り前・接続前に拒否するよう修正。リンクをunlink/chmod/修復せず、既存peerへ終了要求も送らない。worker上の検証境界のままで、Fcitx loopへのfilesystem I/Oは追加しない。protocol/IPC framing/既定deadline値は変更しない。共通Linux readerのため専用設定ON/OFF双方を確認した。

- ON：18ターゲット179成功・fixture入口2 skip。Ownerの別profile接続拒否とLinuxPeerの接続/送信拒否を追加し、元key/aliasのinode・link数2・mode・内容と、元peerの生存を確認。旧52ケースを含む既存資産も保持。36.189秒、RX上限1,089,381 bytes、peak 7,261,245,440 bytes。
- OFF：既存6ターゲットと新規readerケース、62成功。30.040秒、RX上限5,965,081 bytes、peak 7,261,257,728 bytes。
- ON staging構成復元：13.832秒、全18ターゲットは対応入力cacheを再利用。ON/OFF集計を別JSONに保存し混同しない。jobs=2・取得禁止・隔離HOME/XDG・既存cache・60GiB/取得2GiB制限を維持。

検査時点のhardlink拒否を確認したもので、同UIDの能動的なmetadata差替えや全TOCTOU解消は未証明。コピーされた同一keyのprovenance、停止後の所有keyの安全な再利用、満杯時の入力順序/救済、永久I/O/runtime、実frontend/実serverと全6系統CIは引き続き未達・未検証。利用可能toolにworkflow dispatchはなく、gh導入/認証回避は行わない。factory常時拒否・Enabled=False、2A未完了・2B移行不可を維持して独立作業を継続する。


## 2026-11-17追加方針：既知の未送信入力だけを英数へ復帰

ユーザーは「まだserverへ送信しておらず未確定表示もないキーに限り、元の入力欄へ順送りして一時的に英数入力へ戻す」方針を明示的に許容した。送信済み/適用結果不明の入力は対象外とする。

`InputPipeline::BeginUnsentFallback`を追加し、初期化が失敗した場合に限り、準備未完了・preedit/compose/outcome/delivering無し・未翻訳の物理raw frameだけを対象にする。翻訳/RPCを再開せず、既存Defer一件ずつのdelivery hookで元IC/focus/現在IMEと有効性を再検査して送る。新規入力の順序も同じqueueで保ち、配送後に旧config成功が届いても再開しない。focus変更/配送中断/owner破棄では残りと配送中frameを保持し、自動再生しない。通常のraw転送後もDeliveryValidを照合する。

FocusInが自動投入するmode設定が先頭にあるため、単なるphysical-only判定では製品から復帰を開始できなかった。自動初期modeだけにruntimeタグを付け、64bytes以下の既知commandと厳密一致する場合だけ未送信の設定を除外する。ユーザー操作のmode/candidate/reconversion要求は除外せず、復帰条件不成立として保持する。archiveからこの破棄権限は復元しない。利用者には変換不可・未送信キーの無変換転送・切替による再試行を表示する。

7つのpipeline試験で、raw押下/keyupの一回転送・翻訳/RPC無し・late ready無効、既存preedit/compose/応答/送信可能要求等の拒否、準備済みpipelineの拒否、focus変更時の保持、再入arrivalの順序、途中配送の保持、自動modeタグとユーザー操作の分離を確認した。さらにarchiveでタグ権限が戻らず元commandが保持される1件を追加した。再入注入は公開SDKの制御scheduler、通常の順送りは実EventLoopを使う隔離fixtureであり、実IMEではない。

`P2/run_unsent_fallback_final_20261117.py`で製品stage_inputsと18ターゲット187成功・fixture入口2 skip（29.223秒、RX上限5,245,010 bytes、peak 7,318,134,784 bytes）。mode前置設定/表示通知の修正前の成功もそれぞれlogを保持し、最終版と区別する。OFF62の前段成功は保持、今回はLinux専用frontendのためOFF再実行と混同しない。jobs=2・取得禁止・既存cache・76資産/元差分を維持する。

直前e63470a80のLint `44003751932`、Linux limited `44003751899`、Zenz `44003752038`は成功し、リモートHEAD一致も確認した。今回のSHAへ旧CI成功を流用しない。

**この変更はqueue満杯時の回復ではない。** 既存16件上限で既にsuspendした入力、結果不明の要求、表示済みpreedit、無制限な入力流入・再入、永久I/O、停止後keyの安全な再利用は依然未解決。未送信復帰の許容を、未知の要求のreplayや合格条件緩和へ広げない。実frontend/実server・全6系統CIも未検証。factory常時拒否とEnabled=False、2A未完了・2B移行不可を維持する。


## 2026-11-17継続：保存不能と保存確認の境界

再開基点は`7056951ede6cc09eb34dad7865d63259f84dafad`。既存worktree/branchを継続し、GitHub APIと既存SSH認証のls-remoteでmain `b489fca1561bf12ff6b43205378220163d71c21c`・作業branch HEAD一致を再確認した。元ステージ済み5ファイルのdiff hash、76資産hash、既存cacheの存在を再照合した。適用される`.agents/AGENTS.md`に従って設計/実装担当を使用した。

残課題3の保存経路で、既存0700 directory内のtemporary作成がumaskで0000/0200/0400になると、開いた書込みFDによるwrite/fsync/renameが成功し、次回読めないsnapshotでも成功を返す問題を合成fixtureで再現した。`resume-save-failure-red-v2-20261117.log`の権限試験失敗が修正前の証拠。private directoryに実効0700を要求し、自分が新規作成したtemporaryをwrite前にfstatして本人所有・regular・single-link・実効0600を要求する。権限不足はtemporaryを除去して失敗とし、既存file/directoryをchmodして修復しない。通常configの権限契約は維持する。UIは保存失敗時に「保存を確認できなかった・入力はメモリに残る」と表示し、rename後の不確かな保存をファイル不存在と断定しない。

追加4試験ではumask3種類、新規directoryが0000になる場合、既存0500 directoryの非修復、partial write ENOSPC/file fsync/rename/directory fsync/root fsyncの5故障を検証した。faultごとに注入到達を要求し、既存snapshotのinode/mode/内容不変を確認。rename前の失敗はtemporaryを除去し、rename後の同期失敗は完全な新snapshotを残してfalseを返す。linker wrapは試験だけで使い、共有library内へ到達しない初回失敗を受けて当該testだけlinkstatic=Trueとした。製品hookは追加しない。既存index失敗試験も再実行し、snapshot保持・latest sentinel不変・durable=falseを確認した。

最終`P2/run_save_failure_v2_20261117.py`でstage_inputsと限定18ターゲット191成功、fixture入口2 skip（25.731秒、RX上限561,293 bytes、workspace peak 7,372,394,496 bytes）。変更依存のasync_config/input_recoveryを実行し、他16ターゲットは対応cacheを利用。OFF62と旧52ケースの既存証拠を保持し、今回のOFF再実行とは扱わない。Linux専用frontendとtest-only BUILDの変更で、共通protocol/OS分岐は変更しない。jobs=2・取得禁止・隔離HOME/XDG・既存Bazel9.0.2/cacheを維持した。buildifier/diff検査成功、actionlint/clang-formatは未導入・未実行。

途中の`resume-save-failure-final-20261117.log`では、既存FreshProcessCanInspectAfterWriterExitのwriter子が通常archive完了後のWaitForProcessExitで即falseを返し失敗した。root mutexのtry_lock競合が候補だが原因は未確定。最終再実行は成功したものの、初回失敗を消さず、製品の安定した400ms回収保証に読み替えない。3500ms注入では約390msの待機後に未回収/durable=falseという既存判定を維持する。最初のred起動はBazel network profilerがsandbox内でcrashしたため、既存graph検証と同じexperimental_collect_system_network_usage=falseで無効化し、以後は独立RXカウンタで資源監視を継続した。

満杯経路も設計レビューした。初期化中の16件目からfallbackへ切り替えるだけでは、fallback Defer未処理/配送hook再入時にも再び満杯となり17件目が先行する。上限増加・破棄・送信済みreplay・frontend専用block API流用は採用しない。一般満杯時の順序/回復は未解決で、今回queue動作を変更しない。

保存不能時の完全保全、手動救済、停止後自己所有keyの再利用、永久filesystem/exec I/O・worker/runtime終了、実frontend/実serverと最終SHA全6系統CIは未達・未検証。今回の変更は保存成功の条件を厳密にする限定改善であり、A5/2A合格ではない。factory常時nullptr・Enabled=False、2A未完了・2B移行不可を維持する。実IME/server/tool起動、既存IME/システム設定変更、main統合、新規取得/ツール導入は行っていない。最終SHAのstaging/remote/CI結果は完了報告と新規ローカルログへ記録する。


## 2026-11-17受入範囲凍結と2A残実装の最終監査

基点`a17c8286dc78bac7fe71d1a4e5ac640559b535bc`、既存`feat/ubuntu-phase2a`/worktreeを継続。mainはls-remoteで`b489fca1561bf12ff6b43205378220163d71c21c`のまま。最優先で`1d5d85c2a`へAGENTS.md/PLANS.md/計画/A5設計/CI方針の凍結を記録した。現在の受入条件は各冒頭の「Phase 2A受入範囲の凍結」で、過去の実frontend/server未実行・永久kernel I/O完全回収を理由とする2A未達記述を上書きする。これらを実行済み/解決済みとは扱わない。

具体的な障害リスクを質問し、ユーザーは次の4点を明示許容した。

1. 16件満杯時は受理済み分を順序どおり保留し、新規分を受理前拒否して通常入力へ戻す。新しい通常入力が手動救済前に先に表示され得る。受理済み分の再送/破棄許可ではない。
2. 保存先障害時は稼働中の保持・失敗通知・手動確認/保存までを2A必須とする。終了後まで必ず残す保証は将来課題で、未保存メモリはプロセス終了で失われ得る。
3. 停止後keyは自己作成時の所有記録付きだけ再利用する。記録のない旧keyは自動移行/削除せず保持・拒否する。
4. 変換sessionは入力欄ごとに独立させ、アプリ/全体共有設定によるsession/取消共有を行わない。モード設定の共有方針は維持する。

### 実装と再利用した限定試験

- **有界受付/回復**：Submitのtrueは受理済み・消費、falseは受理前拒否と明記。16件満杯時は最初の停止理由、pending/preedit/delivering/outcomeを保持し、以後自動配送しない。UIは保留と新規キーの無変換通過を通知し、journalを消さず旧preedit/candidate表示を隠す。明示「Retry conversion for new input」は旧recordをprocess registryへ残してfresh pipeline/sessionを作り、旧入力を再生しない。保持枠32件を超えれば新規受付を拒否して通常入力を維持する。
- **非同期frontend/session**：poolはIC UUID単位のsessionを作り、取消済みclientを再利用しない。旧clientのdeleterは新登録を消さない。初期化callbackにpipeline専用generationを追加し、通常keypressで増えるepochとは分離。GET_CONFIGの受付拒否も明示失敗へ進め、callback待ちに固定しない。既存pipeline試験の満杯確認を拡張し、送信中満杯/配送hook再入の2件、既存frontend境界に全3policyでの二IC独立・取消・fresh retry・旧deleterの1件を追加した。
- **手動救済**：既存Show/Save/Readを維持し、最大16KiB UTF-8ページと明示Next操作で保留record全体を確認できる。group/停止理由、preedit、pending/compose、押下/解放、結果不明配送/既適用かもしれない結果を区別する。元IC/focus/現在IME/sensitive/epochを照合し、入力/IPCの再送・自動commitは行わない。ページ終端/UTF-8と不確かなoutcome保持の2件を追加。保存失敗のメモリ保持と通知は既存実装/試験を再利用する。
- **停止後key**：子のfresh O_EXCL予約直後だけ`.session.ipc.owner`をO_EXCL/0600で作成し、profile/key device・inode、keyのstatx birthtimeへ結合する。親事前検査と子の継承launch lease下でNOFOLLOW/UID/単一link/0600/所有記録一致とkey OFD非破壊取得を確認。入口でkeyをunlink/truncateせず、実更新は既存ProcessMutexのOFD取得後のみ。正常停止後の新scope再起動で同inode/markerを保持する試験と、不正marker時のkey/marker不変拒否の2件を追加。既存peer非adopt・管理保存のcold-start禁止・同scope cleanupの暗黙再起動禁止は維持。birthtime非対応filesystem/markerなし旧資産はfail-closedで2B環境確認事項とする。
- **通常終了**：既存archive子の終了回収が再び即falseとなったため、root mutexを一回try_lockして失敗する経路を、既存の固定390ms期限内で最大1ms刻みのtry_lock再試行へ変更した。後続native joinも同じ残予算を使い、focus/IME切替/通常Cancelには待機を追加しない。即時失敗の原因を直接計測で断定したものではない。既存archive/worker/child試験を再利用し、3500msは予算内未回収という判定を維持する。

### 最終検証と成果物

`P2/run_scope_completion_final_20261117.py`で製品stage_inputsと18ターゲット198成功・fixture入口2 skip。20.562秒、RX上限564,757 bytes、workspace peak 7,489,347,584 bytes。変更依存9ターゲットを実行し、9ターゲットは対応cacheを再利用。手前のowner限定14件成功と、統合v2の18ターゲット成功も別ログへ保持した。初回owner試験はsandboxが合成abstract bindをEPERMで拒否して失敗し、fixture exit14/Python合成bindで環境原因を確認した。以後、承認済み合成fixtureだけを許可環境で実行し、製品IME/server/toolは起動していない。

既存`run_owned_child_probe.py`は24シナリオ成功（`resume-scope-owned-child-probe-v2-20261117.log`、11.288秒）。最初はsystem compilerの-Werrorがtry_lock戻り値未使用を検出し、その修正後に再実行した。通常終了150ms gracefulとcreator順序の正負例、3500ms未回収を保持し、永久停止からの完全回収証明へ広げない。旧OFF62/旧52ケースの証拠は保持し、今回のOFF再実行とは扱わない。新規依存取得なし、既存Bazel9.0.2/cache、隔離HOME/XDG、jobs=2/60GiB/新規取得2GiB制限を維持する。buildifier/Python構文/diff検査成功。actionlint/clang-formatは未導入・未実行。

設計担当の最終コード監査で、凍結した2A必須範囲の新たな具体的安全違反は見つからなかった。旧callback排除、寿命guard、session独立、pool deleter、key所有とOFD排他、workerへのfilesystem分離を確認した。限定試験成功を受け、factoryを正規MozcEngine生成へ接続した。`Enabled=False`は維持し、ロード/導入は実施しない。stagingは`PHASE2B_CANDIDATE_PENDING_FULL_CI`とし、factory常時拒否という旧ラベルを使わない。最終commit後の新規ディレクトリへmanifest/hash・NODELETE・限定export・辞書dataset不変を記録する。

### A1〜A7の凍結範囲による判定

| 条件 | 判定 | 証拠・限界 |
|---|---|---|
| A1 基点・来歴 | 達成 | main/branch基点、既存由来manifest/ライセンス/辞書入力を維持 |
| A2 独立性 | 達成（2A） | 専用ID/profile/IPC/export、既存peer非adopt、所有key限定再利用と負試験。実Hazkey同時ロードは2B |
| A3 ビルド・staging | 達成（2A候補） | 専用.so/server/tool build、既定無効・factory接続。実ロード/配置後動作は2B |
| A4 callback/寿命 | 達成（2A） | 限定fixtureの取消/世代/一回適用/再入/IC独立/保留を確認。実frontendは2B |
| A5 応答性・入力安全 | 達成（凍結2A範囲） | 有界受付前拒否と受理済み保留、明示fresh retry/手動確認、通常終了の残予算。実表示測定は2B、保存不能終了後保全と永久kernel回収の網羅保証は将来課題 |
| A6 回帰・CI | 部分達成 | ON198、旧OFF62を保持。最終対象SHAの全6系統は未実行 |
| A7 資産/ホスト保護 | 達成 | 元staged差分/76資産hash/cache保持、資源制限内、ホストIME/システム変更なし |

**真の残ブロッカーは最終対象SHAの全6系統CI成功確認。2A全体はその証拠が揃うまで完了とせず、現時点で2B移行不可。** 利用可能GitHub toolにworkflow_dispatchがなく、ghも未導入のため、認証回避/新規ツール導入はしない。手動操作はGitHub Actionsの[Secure Offline Checks](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/workflows/secure-offline.yaml)→Run workflow→`feat/ubuntu-phase2a`を選択。最終push SHAとrun/job head_sha一致、およびLinux/Windows/macOS/Android/Lint/Zenzの6系統成功を確認する。通常pushの3系統成功は代替証拠ではない。

2Bへは実Fcitx5ロード・Wayland/X11・実打鍵/表示遅延・実frontend/server・Hazkeyとの隔離同時ロード・T00配置移動後動作を移管する。CIが揃っても2B実行には別途承認が必要。将来課題は保存先障害時の終了後完全保全、永久kernel I/Oの完全回収、同一UID敵対操作の網羅証明。既知UAF/通常の無期限待機/具体的重大脆弱性を将来課題へ移すことは認めない。新たな仮想故障条件を合格条件へ追加しない。

## 2026-11-20 Windows CIの修正

旧対象 `aef66a6d2` の[フルCI](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/44244443575)は再実行でも失敗した。Linux・macOS・Android・Lint・ZenzとWindows x64は成功。Windows ARM64のビルドとテストは、MSVC 14.52のSTLがClang 22以上を要求するためコンパイルで停止した。Binary no-network checkは生成辞書4点の不足でパッケージビルドが止まり、バイナリ検査は未実行だった。

Windows ARM64用LLVMの固定版を22.1.8に更新し、配布元のサイズとSHA-256を照合した。[公式配布ファイル](https://github.com/llvm/llvm-project/releases/expanded_assets/llvmorg-22.1.8)を使用する。Binary no-network checkには通常のWindows CIと同じdaily辞書準備手順をパッケージビルド前に追加した。変更箇所はARM64用アーカイブの定義と辞書準備の1 step。YAML・Python構文、既存の6 workflow呼出し、辞書準備手順の一致、差分を静的検査した。修正の成否は修正後SHAのフルCIで判定する。

## 2026-11-30 Windows CIの再検証

修正後の `732215901` で起動した[フルCI #7](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46340529780)では、Windows本体の失敗が2件から6件へ増えた。依存ジョブのスキップは前回と同じ5件。Linux・macOS・Android・Lint・Zenzは成功した。

- x64 build/test、universal build、ARM64 lifecycle baseline、別枠のOffline config testsは、MSVC 14.52のSTLによるClang 22以上の要求で停止した。これら5件は前回成功していた。[x64のコンパイルログ](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46340529780/job/141591564159)
- ARM64 build/testはClang 22の組み込みヘッダーをBazelが外部の絶対パスと判定して停止した。[ARM64のコンパイルログ](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46340529780/job/141591564133)
- Binary no-network checkではdaily辞書準備が成功した。パッケージビルド以降の検査結果は別途判定する。[ジョブ詳細](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46340529780/job/141590870695)

x64用LLVMも公式の22.1.8へ更新し、rules_cc 0.2.17のWindows設定では、実際に使うclang-clの `-print-resource-dir` 出力から組み込みincludeを登録するようにした。既存のBazel 9.0.2でダウンロードを無効にしてパッチ適用とrules_ccの読み込みを確認した。Windows実行の合否は次の対象SHAで判定する。

## 2026-12-01 Windows scorer のオフライン検査

調査基点は `feat/ubuntu-phase2a` の `b90b4b974`、比較元は `origin/main` の `b489fca15`。[フルCI #7の検査ログ](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46340529780/job/141590870695)で、辞書準備とパッケージビルドの成功後、scorer の `ws2_32.dll` import で停止したことを確認した。

Windows scorer は子の llama-server に `--host 127.0.0.1 --port 0` を渡す。子自身が確保したポートを、その起動専用の匿名パイプから読み取り、期限内に認証付き probe が成功して子の生存を確認したときに利用可能とする。親での Winsock 初期化・仮 bind・リンクを削除した。生成ポートをログに出さず、WinHTTP の自動リダイレクトも無効にした。固定版の待受通知の形式を使うため、llama.cpp 更新時は起動試験も必要。[ポート確保](https://github.com/ggml-org/llama.cpp/blob/620d2225cc436ab0b001e3200e590e3b286ef9ab/tools/server/server-http.cpp)・[通知の出力](https://github.com/ggml-org/llama.cpp/blob/620d2225cc436ab0b001e3200e590e3b286ef9ab/tools/server/server.cpp)

| 検証 | 結果 |
|---|---|
| 修正前の Windows x64 scorer をクロスビルドして既存の import 検査を実行 | CI と同じ `ws2_32.dll` 違反で失敗 |
| 修正後の Windows x64 / ARM64 scorer を同じツールでビルドし、両 PE に既存の import・文字列検査を実行 | 両方とも成功。ソース検査・runtime lock 照合も成功 |
| 待受通知パーサーの GoogleTest をホストで実行 | 2件成功。CRLF の全分割位置、別アドレス、範囲外のポート、末尾の混入文字、過長行からの復帰を確認 |

クロスビルドには一時領域の LLVM-MinGW 20261117 UCRT 版を使用した（取得 84,103,316 bytes、配布 SHA-256 照合済み）。検査ルール・CI 定義・Ubuntu 用コードの変更はない。Windows 上の MSVC/Bazel ビルド、インストーラー内の PE、scorer と同梱 runtime の起動・推論は最終 SHA の手動フル CI で判定する。2A の完了条件は同一 SHA の全6系統成功。

## 2026-12-03 Windows 旧版比較用 MSI のビルド環境

`cf20e887d` の[フル CI・4回目](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46572502083/attempts/4)では、現行版の ARM64 ビルド・テスト、インストール済み Zenz 監査、Binary no-network check が成功した。比較用の旧版に切り替えた後のビルドで、Bazel が Clang 22 の標準ヘッダーを外部の絶対パスと判定した。Windows x64 テストには Ninja の署名 URL が期限切れとなった依存取得エラーが残った。[旧版ビルドログ](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46572502083/job/143975929517)・[依存取得ログ](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/46572502083/job/143975932041)

現行版の x64 ホストからの ARM64 ビルドは windows-2025 で継続する。比較用 MSI は別の windows-2022 ジョブで固定コミット `c986db2c611c7255ba92b1d44fc6ac3fb6b098bf` をチェックアウトし、同コミット指定の LLVM 20.1.1、Visual Studio 2022 の ARM64 クロスツール、同じ run の辞書から生成する。旧版からの更新監査と現行版同士のパッケージ比較は、それぞれが必要とする MSI の生成完了を待つ。[Windows 2022 ランナーの構成](https://github.com/actions/runner-images/blob/main/images/windows/Windows2022-Readme.md)

Windows CI の依存取得では Ninja の固定配布 URL が HTTP 618 を返した場合に限り、新しいリダイレクトで1回再試行する。現行・旧版双方の依存取得コードに模擬応答を与え、x64・ARM64 の再試行、SHA-256 不一致の拒否、404 の即時失敗、検証済みキャッシュの再利用を確認した。workflow の YAML、PowerShell 構文、監査ジョブと成果物の対応も検査した。旧版 MSI を用いた実際の更新試験と x64 のテスト結果は、修正後 SHA の手動フル CI で確認する。

## 2026-12-04 Windows ARM64 の監視テスト

[6baf0c1d7 のフル CI](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/47036078868)で旧版 MSI、更新監査、Windows x64 テストが成功した。ARM64 では 254 テストターゲットを実行し、session_watch_dog_test だけが失敗した。個々のアサーションの出力は残っていない。macOS の cache_deps には GitHub がホストランナーを確保できなかった旨の注記がある。[ARM64 テスト](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/47036078868/job/144013402163)・[macOS ジョブ](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/47036078868/job/144012498529)

テストの固定 sleep と5件で尽きる CPU 負荷データを置き換えた。模擬時計の間隔を固定し、5サンプル処理済みの通知を期限付きで待つ。低負荷は Cleanup 5回、高負荷は0回を検査する。ARM64 の失敗ログを出すため Bazel に --test_output=errors を指定した。ホスト上で依存取得を禁止し jobs=2 で対象を3回実行、すべて成功（各12.1秒）。Windows ARM64 での成否と全6系統の完了は修正後 SHA のフル CI で判定する。

<a id="phase-2b-smoke-20261210"></a>

## 2026-12-10 Phase 2B 最小スモーク

**指定VMのX11・GTK3経路で最小スモーク5項目を確認した。ライブ変換は設定228 msに対して描画まで235.1 ms。重大な製品不具合は観測されず、VMは試験後に正常停止した。**

### 対象と環境

- Phase 2Aの対象は `feat/ubuntu-phase2a` の `d30f6e71169ed54c38b42757f0b47ef5b21039f5`。GitHub Actionsで同一SHAのフルCI（attempt 2、6系統を含む30ジョブ成功）を確認した。調査時の `origin/main` は `b489fca15`。[CI実行結果](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/47278590439/attempts/2)
- 成功runの公開成果物18件にはFcitx5専用一式がなく、Linuxの `mozc.zip` は通常版server・IBus等の構成だった。ユーザー承認により、同一SHAのclean checkoutで `//unix/fcitx5:stage_inputs` をビルドした（release、`--//:linux_mozkey=true`、jobs=2、外部依存取得禁止）。`stage_phase2a.py` で生成し、転送前とゲスト導入時に79ファイルすべてのSHA-256を照合した。manifestのSHA-256は `4ae10c4849fc8ef6fae0c796caabd1c68b4fae9a3f6196ba1621d000d7ec4e8a`。[公開成果物一覧](https://api.github.com/repos/Minoru-kuma/mozkey_forubuntu_mk/actions/runs/47278590439/artifacts)・[Linuxパッケージ定義](https://github.com/Minoru-kuma/mozkey_forubuntu_mk/blob/d30f6e71169ed54c38b42757f0b47ef5b21039f5/src/unix/BUILD.bazel#L90-L112)
- 既存VM・対象イメージは見つからず、ホストのKVMは通常ユーザーで利用可能だった。準備時のディスク空き239 GiB、利用可能RAM 3.4 GiB。承認後、作業領域に展開したQEMU 10.2.1で2 vCPU・RAM 2 GiB・12 GiBの仮想ディスクを使用した。公式amd64 cloud image（SHA-256 `28e6cfe70a195c262710462f8047639f7948b48adcb4a3f1417fe1a53850ab6d`）は配布署名と照合した。[Ubuntu公式イメージ](https://cloud-images.ubuntu.com/releases/26.04/release/)
- ゲスト内でUbuntu 26.04.1 LTS、kernel `7.0.0-44-generic`、x86_64、Fcitx5 `5.1.19-1`、GTK3 `3.24.52-0ubuntu1`、GTK frontend `5.1.6-1`、Xvfb `2:21.1.22-1ubuntu1.3` を確認した。ゲスト用の依存169パッケージ（計101,758,428 bytes）は署名済み索引のSHA-256と照合して転送し、ゲスト内のローカルファイルから導入した。

### 手順と観測結果

ゲストの専用ユーザーで `dbus-run-session` とXvfb（`:72`）を起動し、GTK3の入力欄を2つ表示した。ゲストのFcitx5グループに `keyboard-us` と `mozkey` を置き、`fcitx5 --enable mozkey`、`fcitx5-remote -s mozkey` で選択した。入力はX11 XTESTのキー押下・解放で行った。

| 検証範囲 | 操作と実測 |
|---|---|
| 導入・ロード・起動 | ゲストの `/usr` 配下へ配置し、転送元を移動。Fcitx5のログで `Loaded addon mozkey`、プロセスマップで `fcitx5-mozkey.so`、入力時のPID 5569の実体で `/usr/lib/mozkey/mozkey_server` を確認。 |
| ひらがな・変換・確定・取消 | `ni` →「に」、`nihongo` →「にほんご」。Spaceで「日本語」に変換し、Enterで1回確定した。続く「か」をEscで取り消すと、入力欄には確定済みの「日本語」だけが残った。 |
| ライブ変換と表示遅延 | ゲストの `conf/mozkey.conf` で `LiveConversion=True`、`LiveDelay=228`。最終キーから追加操作なしで「にほんご」が未確定の「日本語」になり、Enterで確定した。最終キー送出直前から該当文字列を描画したGTKフレームの `after-paint` まで、ゲストの単調時計で **235.1 ms**（1回）。ひらがな「に」は初回 **3.8 ms**、再試験 **4.7 ms**。物理キーボード・モニターでの遅延は未計測。 |
| 入力欄切替・無効化・終了・復旧 | Tabで2欄目へ移り「か」を確定。1欄目は「日本語」のまま。IMEを無効化して打った `a` は2欄目に直接入った。`fcitx5-remote -e` からFcitx5と専用serverの両終了を検出するまで49.7 ms。同じprofileでFcitx5を再起動し、新しい専用server（PID 5596）で同じGTK入力欄へライブ変換・確定できた。 |
| 専用profile・IPCとホスト分離 | ゲストの `~/.config/mozkey` は0700、`.session.ipc` は0600。鍵に対応する抽象Unixソケットの待受inodeと、専用server（照合時PID 6602）が開いたFDの一致を確認した。ゲストに設けた模擬Hazkey/Mozcディレクトリの比較ファイルはハッシュ一致、追加ファイル0件。 |

初回は復旧確認の `fcitx5-remote -n` がD-Bus経由で別のFcitx5を自動起動し、Mozkey有効で起動したプロセスがD-Bus名を取得できなかった。試験側の起動待ちをD-Busの `NameHasOwner` に変更し、同一バイナリ・同一profileで上表の復旧とライブ変換を確認した。IPC照合ではプロセス名を表示するツールに依存せず、ゲストの `/proc/net/unix` と専用serverのFDを照合した。

QEMUには共有フォルダ・クリップボード・ホストdisplay・D-Busを渡さず、ゲストの外向き通信を制限し、管理用SSHをホストのループバックに限定した。ゲストに9p・virtiofs・NFS・CIFSマウントは0件。試験中、ホストのHazkey・Fcitx5・個人設定の操作は0件。試験ログと停止済みVMは作業領域の `.local/ubuntu-phase2b/` に保存した。観測値は `vm/observations.jsonl`、GTKの描画記録は `vm/frames.jsonl` にある。

**最小スモーク終了時点では2Cを開始しなかった。** Wayland・Qtでの実入力、実Hazkeyとの同時ロード、撤去・再導入、反復・障害試験などは今回の範囲外。A8〜A11の全条件の達成判定は保留する。[Phase 2受入条件](phase-02-plan.md)

<a id="phase-2c-host-20261210"></a>

## 2026-12-10 Phase 2B完了承認と2C実ホスト試験

ユーザーは2Bを完了とし、実ホストでの2C実行を承認した。2Bで未実施のWayland・Qt実入力、VMでの実Hazkey同時ロード、撤去・再導入、反復・障害試験、物理表示の遅延は未検証として引き継ぐ。A8〜A11の全条件の合格を推定しない。

作業基点は2B結果 `5ad9adde4`、製品は同じ `d30f6e711`。stagingのmanifest SHA-256と全79ファイルを再照合し、ホストの配置先に既存ファイルが0件であることを確認した。実ホストはUbuntu 26.04.1 x86_64、Fcitx5 5.1.19-1、fcitx5-hazkey 0.2.1-1。既存グループの順序は `keyboard-jp`、`hazkey`、既定IMEは `hazkey`。既存のMozkey専用profileディレクトリは空だった。

配置・設定変更前に、Fcitx5設定、Hazkey設定・データ・学習領域、既存Mozkeyディレクトリを私有の退避先へコピーし、通常ファイル91件のSHA-256を原本と照合した。個人データ・ハッシュ一覧はローカルのみ。

### 実ホストでの結果

**2C完了。実ホストでT00とT14を確認し、A12を今回の検証経路で達成した。** 最終グループは `keyboard-jp → hazkey → mozkey`、両アドオンは有効。既定IMEと終了時の選択は `hazkey`。再起動直後の初回入力については下記の制約が残る。

| 対象 | 確認方法と観測 |
|---|---|
| T00 配置・起動 | ユーザーがsudo配置・必要時の撤去と、Fcitx5設定変更・再起動のタイミングを個別承認し、本人がローカル端末で認証。2Bのmanifestから専用server/tool、addon、定義2件、アイコン8件、文書66件を追加した。最終配置79件は全件root所有・SHA-256一致。`/usr/lib/mozkey/mozkey_tool` の単語登録と `/usr/lib/mozkey/mozkey_server` の実行を確認した。 |
| 同時ロード・入力 | GNOME/Waylandセッションで常用している同じFcitx5へ、ホスト上の試験用X11画面（Xvfb）のGTK3入力欄を接続した。合成打鍵はこの画面に限定。Hazkey → Mozkey → Hazkeyの各段階で `nihongo` のpreedit、変換、Enterで「日本語」の確定を確認した。最終Fcitx5 PID 143985のマップに両アドオンが存在した。 |
| ライブ変換 | Mozkeyの専用設定で一時的にliveを有効化。設定228 ms、最終キーの送出コマンド開始からGTKの `after-paint` まで239.8 ms（1回）。追加打鍵なしで未確定の「日本語」が描画され、Enterで確定した。計測後に一時設定を削除し、Mozkeyのライブ変換設定を導入前の既定値に戻した。 |
| 辞書独立・候補 | 専用toolで合成語1件をMozkey辞書に登録した。実Fcitx5のD-Bus試験用入力コンテキストで同じ読みを送り、Mozkeyの先頭ページに登録語が出ること、選択後の確定値が登録語と完全一致することを確認。Hazkeyでは同じ読みの候補10ページを末尾まで確認し、登録語の出現は0件。初回の候補照合は注釈込みの表示文字列と単語そのものを比較して不一致になり、選択後の確定値で検証し直した。合成語はMozkey側のみに残した。 |
| IPC・プロセス | `~/.config/mozkey/.session.ipc` は0600。鍵に対応する抽象Unixソケットの待受inodeをMozkey専用server（最終PID 144039）のFDと照合し、Hazkey server（PID 8365）が同じ待受FDを持っていないことを確認した。 |
| 無効化・復旧 | Fcitx5の `SetInputMethodGroupInfo` でMozkeyだけを外し、`SetAddonsState` と `Restart` で無効化した。Hazkeyは有効で、専用serverとMozkeyアドオンのマッピングは消えた。Hazkey単独での変換・確定を確認した後、同APIでMozkeyを再追加し、同じ専用profileで双方の入力を確認した。 |

**再起動時の観測。** 無効化直後と再追加直後の各1回、Hazkeyで合成入力の先頭 `n` がpreeditに出た後、次のキーで読みが「い」になり、期待する「日本語」を確定できなかった。どちらも設定を変えずに再入力すると成功した。最終確認では、再起動後にHazkeyのライブラリがロードされて同じFcitx5 PIDが2秒間続いたことを確認してから入力し、初回から両IMEで成功した。原因は未特定。2秒はこの1回の確認条件で、無損失を保証する待ち時間ではない。

**最終差分。** 元のFcitx5設定との項目比較では、グループ末尾のMozkeyと有効アドオン一覧のMozkeyが追加された。初回に `EnabledAddons=mozkey` を直接書いた際は有効状態にならず、Fcitx5の `SetAddonsState` APIで保存・反映した。Mozkeyの専用保留入力スナップショットと索引はローカルに保持した。

Hazkeyの設定・共有データおよび既存Fcitx5の `conf/` にあるファイルは、導入前と内容・所有者・モードが一致した。Hazkeyの `memory/` の既存84ファイルは欠落・追加0件、所有者・モードの変更0件、内容のハッシュ変化56件だった。試験ではHazkey自身でも変換・確定しており、学習データ全件のバイト同一性は主張しない。バックアップによる書き戻しは行っていない。非公開の退避・照合記録は `.local/ubuntu-phase2c/` に置いた。

今回の実入力は実ホストのX11/GTK3経路。ネイティブWayland・Qtアプリでの通常入力、物理画面の遅延、実ホストからのファイル撤去・再導入は未検証。製品は2AフルCI通過の同一SHAを使用し、再実装・再ビルドは0件。2Cで作業を終了した。

### 導入後の日本語表示更新（2026-12-11）

実装 `9683845dc`。Mozkey 専用の日本語カタログに、設定、入力モード、メニュー、警告、保留入力の確認・保存・再開、中断理由の表示文を収録した。`msgfmt --check` が成功し、ソースとカタログの66件が一致した。既存キャッシュからアドオンをビルドし、Bazel の `input_recovery_test` と `input_pipeline_test` が成功した（後者はキャッシュ）。

Ubuntu 26.04.1 実ホストでは、既存79ファイルと旧マニフェストの一致を確認し、Mozkey のアドオン・同梱ソース・翻訳の差分8件を配置した。配置後の81ファイルすべてで root 所有と新マニフェストの SHA-256 一致を確認した。GNOME Wayland セッションの Fcitx5 を1回再起動し、入力メソッドグループの構成と Mozkey・Hazkey の有効状態を確認した。設定ツールが使用する `GetConfig` のアドオン・入力メソッド両経路で、7項目と9選択肢の日本語表示名を確認した。実ホスト上での警告の再発や、Wayland アプリでの Enter・Backspace の挙動はこの更新では検証していない。
