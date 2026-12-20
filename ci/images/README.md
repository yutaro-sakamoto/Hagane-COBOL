# CI images

The Linux test jobs of the CI (`.github/workflows/test-all.yml` and
`windows-generate-test-scripts.yml`) run in containers. Installing their
packages in every job took from 20 seconds to 4 minutes, depending on the
mirror. The images built from these directories have the packages already
installed:

| Directory | Base | Image |
|---|---|---|
| `ubuntu-26.04/` | `ubuntu:26.04` | `ghcr.io/<owner>/hagane-cobol-ci:ubuntu-26.04-<hash>` |
| `almalinux-9/` | `almalinux:9` | `ghcr.io/<owner>/hagane-cobol-ci:almalinux-9-<hash>` |

Each directory has an `install-deps.sh`, the list of packages, and a
`Dockerfile` that runs it on the base image.

- `.github/workflows/ci-image.yml` runs before the test jobs. `<hash>` is the
  SHA-256 (all 64 hex digits) of the files of the directory. If an image with
  that tag is in GitHub Container Registry it is used. If not, the workflow
  builds and pushes it, so the first run after a change to these files takes a
  few minutes longer.
  A run never uses an image made from other files than its own.
- `.github/workflows/ci-image-refresh.yml` rebuilds the images every day,
  under the same tags, to pick up package updates.
- Ordinary CI runs never delete images. Only the scheduled
  `ci-image-refresh.yml` does (the `prune` input of `ci-image.yml`; a manual
  dispatch prunes only on the default branch). After rebuilding both images
  it keeps the images it has just built and the ones their tags named
  before, the image whose tag matches the `ci/images/` of each branch of the
  repository (so a branch that changed `ci/images/` keeps its image while the
  branch exists), every version pushed or updated in the last 7 days, and the
  manifests a kept image lists. It deletes the other versions of the package
  `hagane-cobol-ci`: the images of deleted branches and of older commits, and
  the untagged images that daily rebuilds leave, once they are 7 days old.
  - A rerun of a run older than that may find its image deleted: pulling it
    fails (`manifest unknown` or `not found` when the job initializes its
    container). Rerun all the jobs of the run (`gh run rerun <run-id>`,
    without `--failed`; a rerun of the failed jobs reuses the deleted
    digest); it finds or builds the image again.

  A failure to delete is only a warning; the run does not fail.
- When there is no image and none can be pushed (a pull request from a fork,
  whose token cannot write packages), the jobs run on the base image and
  install the packages themselves, as they did before there were images:
  the `test-all.yml` job runs `install-deps.sh`, and
  `windows-generate-test-scripts.yml` installs the few packages it needs to
  generate the test scripts.

To add a package, change `install-deps.sh`. The next CI run builds the new
image.

---

# CI用のイメージ

CIのLinuxのテストジョブ(`.github/workflows/test-all.yml`と
`windows-generate-test-scripts.yml`)はコンテナの中で動く。必要なパッケージを
ジョブごとにインストールすると、ミラーの状態によって20秒から4分かかっていた。
これらのディレクトリから作るイメージには、パッケージがインストール済みである:

| ディレクトリ | ベース | イメージ |
|---|---|---|
| `ubuntu-26.04/` | `ubuntu:26.04` | `ghcr.io/<owner>/hagane-cobol-ci:ubuntu-26.04-<hash>` |
| `almalinux-9/` | `almalinux:9` | `ghcr.io/<owner>/hagane-cobol-ci:almalinux-9-<hash>` |

各ディレクトリには、パッケージの一覧である`install-deps.sh`と、それをベースの
イメージで実行する`Dockerfile`がある。

- `.github/workflows/ci-image.yml`がテストジョブの前に動く。`<hash>`はディレクトリ
  内のファイルのSHA-256(16進64桁すべて)。そのタグのイメージがGitHub Container Registryにあれば
  それを使い、無ければビルドしてpushする。そのため、これらのファイルを変えた
  直後の1回は数分長くかかる。自分と違うファイルから作られたイメージを使うことはない。
- `.github/workflows/ci-image-refresh.yml`が毎日、同じタグでイメージを作り直し、
  パッケージの更新を取り込む。
- 通常のCIのrunはイメージを削除しない。削除するのはscheduleで動く
  `ci-image-refresh.yml`だけ(`ci-image.yml`の入力`prune`。手動実行で削除するのは
  デフォルトブランチのときだけ)。両方のイメージを作り直したあと、作り直したばかりの
  イメージとそのタグが以前指していたイメージ、リポジトリの各ブランチの`ci/images/`に
  タグが一致するイメージ(そのため`ci/images/`を変えたブランチのイメージは、ブランチが
  ある限り残る)、直近7日以内にpushまたは更新されたバージョン、残すイメージが参照する
  manifestを残し、パッケージ`hagane-cobol-ci`のそれ以外のバージョンを削除する。
  つまり、削除されたブランチや古いコミットのイメージと、毎日の作り直しで残るタグ無しの
  イメージが、7日たつと消える。
  - それより古いrunを再実行すると、イメージが削除されていることがある(ジョブが
    コンテナを初期化するときに`manifest unknown`や`not found`でイメージのpullが
    失敗する)。run全体のジョブを再実行する(`--failed`を付けない
    `gh run rerun <run-id>`。失敗したジョブの再実行は削除されたdigestをそのまま使う)。
    イメージを探し直し、無ければビルドし直す。

  削除に失敗しても警告になるだけで、runは失敗しない。
- イメージが無く、pushもできないとき(packagesに書き込めないトークンで動く、
  forkからのpull requestなど)は、ジョブはベースのイメージで動き、
  パッケージを自分でインストールする。イメージを導入する前と同じ動作になる。
  `test-all.yml`のジョブは`install-deps.sh`を実行し、`windows-generate-test-scripts.yml`は
  テストスクリプトの生成に要る数個のパッケージだけをインストールする。

パッケージを追加するときは`install-deps.sh`を変更する。次のCIの実行で新しい
イメージが作られる。
