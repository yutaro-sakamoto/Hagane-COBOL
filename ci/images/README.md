# CI images

The Linux test jobs of the CI (`.github/workflows/test-all.yml` and
`windows-generate-test-scripts.yml`) and the static analysis job
(`static-analysis.yml`) run in containers. Installing their packages in every
job took from 20 seconds to 4 minutes, depending on the mirror. The images
built from these directories have the packages already installed:

| Directory | Base | Image | Used by |
|---|---|---|---|
| `ubuntu-26.04/` | `ubuntu:26.04` | `ghcr.io/<owner>/hagane-cobol-ci:ubuntu-26.04-<hash>` | `test-all.yml`, `windows-generate-test-scripts.yml` |
| `almalinux-9/` | `almalinux:9` | `ghcr.io/<owner>/hagane-cobol-ci:almalinux-9-<hash>` | `test-all.yml` |
| `static-analysis/` | `almalinux:9` | `ghcr.io/<owner>/hagane-cobol-ci:static-analysis-<hash>` | `static-analysis.yml` |

Each directory has an `install-deps.sh`, the list of packages, and a
`Dockerfile` that runs it on the base image.

- `.github/workflows/ci-image.yml` runs before the test and static analysis
  jobs. `<hash>` is the
  SHA-256 (all 64 hex digits) of the files of the directory. If an image with
  that tag is in GitHub Container Registry it is used. If not, the workflow
  builds and pushes it, so the first run after a change to these files takes a
  few minutes longer.
  A run never uses an image made from other files than its own.
- `.github/workflows/ci-image-refresh.yml` rebuilds the images every day,
  under the same tags, to pick up package updates.
- Ordinary CI runs never delete images. Only the scheduled
  `ci-image-refresh.yml` does (the `prune` input of `ci-image.yml`; a manual
  dispatch prunes only on the default branch). After rebuilding all the
  images it keeps the images it has just built and the ones their tags named
  before, the image whose tag matches the `ci/images/` of each branch of the
  repository (so a branch that changed `ci/images/` keeps its image while the
  branch exists), every version pushed or updated in the last 7 days, and the
  manifests a kept image lists. It deletes the other versions of the package
  `hagane-cobol-ci`: the images of deleted branches and of older commits, and
  the untagged images that daily rebuilds leave, once they are 7 days old.
  - The jobs get the image by its tag, not by its digest, and pull it when
    they start. A rerun, even of the failed jobs only (`--failed`, which
    reuses the outputs of `ci-image`), thus gets the image the tag names
    then, not one that a daily rebuild replaced and the prune deleted. The
    jobs of one run may get images of two daily builds, built from the same
    files.
  - Only a rerun of a run whose `ci/images/` no branch has any more may find
    its tag deleted, once that image was last pushed or rebuilt more than 7
    days ago (not 7 days after the run): pulling it fails (`manifest
    unknown` or `not found` when the job initializes its container). Rerun
    all the jobs of the run (`gh run rerun <run-id>`, without `--failed`);
    `ci-image` then builds the image again. The runs from before the jobs
    got the image by tag still name it by digest: rerun all their jobs too.

  A failure to delete is only a warning; the run does not fail.
- When there is no image and none can be pushed (a pull request from a fork,
  whose token cannot write packages), the jobs run on the base image and
  install the packages themselves, as they did before there were images:
  the `test-all.yml` job runs `install-deps.sh`,
  `windows-generate-test-scripts.yml` installs the few packages it needs to
  generate the test scripts, and the `static-analysis.yml` job runs
  `static-analysis/install-deps.sh` on `almalinux:9`.

To add a package, change the `install-deps.sh` of the image the job uses (for
the static analysis, `static-analysis/install-deps.sh`, not
`static-analysis.yml`). The next CI run builds the new image.

---

# CI用のイメージ

CIのLinuxのテストジョブ(`.github/workflows/test-all.yml`と
`windows-generate-test-scripts.yml`)と静的解析のジョブ(`static-analysis.yml`)は
コンテナの中で動く。必要なパッケージをジョブごとにインストールすると、ミラーの
状態によって20秒から4分かかっていた。これらのディレクトリから作るイメージには、
パッケージがインストール済みである:

| ディレクトリ | ベース | イメージ | 使うジョブ |
|---|---|---|---|
| `ubuntu-26.04/` | `ubuntu:26.04` | `ghcr.io/<owner>/hagane-cobol-ci:ubuntu-26.04-<hash>` | `test-all.yml`、`windows-generate-test-scripts.yml` |
| `almalinux-9/` | `almalinux:9` | `ghcr.io/<owner>/hagane-cobol-ci:almalinux-9-<hash>` | `test-all.yml` |
| `static-analysis/` | `almalinux:9` | `ghcr.io/<owner>/hagane-cobol-ci:static-analysis-<hash>` | `static-analysis.yml` |

各ディレクトリには、パッケージの一覧である`install-deps.sh`と、それをベースの
イメージで実行する`Dockerfile`がある。

- `.github/workflows/ci-image.yml`がテストジョブと静的解析のジョブの前に動く。`<hash>`はディレクトリ
  内のファイルのSHA-256(16進64桁すべて)。そのタグのイメージがGitHub Container Registryにあれば
  それを使い、無ければビルドしてpushする。そのため、これらのファイルを変えた
  直後の1回は数分長くかかる。自分と違うファイルから作られたイメージを使うことはない。
- `.github/workflows/ci-image-refresh.yml`が毎日、同じタグでイメージを作り直し、
  パッケージの更新を取り込む。
- 通常のCIのrunはイメージを削除しない。削除するのはscheduleで動く
  `ci-image-refresh.yml`だけ(`ci-image.yml`の入力`prune`。手動実行で削除するのは
  デフォルトブランチのときだけ)。すべてのイメージを作り直したあと、作り直したばかりの
  イメージとそのタグが以前指していたイメージ、リポジトリの各ブランチの`ci/images/`に
  タグが一致するイメージ(そのため`ci/images/`を変えたブランチのイメージは、ブランチが
  ある限り残る)、直近7日以内にpushまたは更新されたバージョン、残すイメージが参照する
  manifestを残し、パッケージ`hagane-cobol-ci`のそれ以外のバージョンを削除する。
  つまり、削除されたブランチや古いコミットのイメージと、毎日の作り直しで残るタグ無しの
  イメージが、7日たつと消える。
  - ジョブはイメージをdigestではなくタグで指定し、開始時にpullする。そのため、
    失敗したジョブだけの再実行(`ci-image`の出力を使い回す`--failed`)でも、その時点で
    タグが指すイメージを使い、毎日の作り直しで置き換わって削除されたイメージは使わない。
    1回のrunのジョブが、同じファイルから作った2日分のイメージを使うことはある。
  - どのブランチにも無くなった`ci/images/`のrunを再実行したときだけ、そのイメージが
    最後にpushまたは作り直されてから7日以上たっていれば(runから7日ではない)、
    タグが削除されていることがある(ジョブがコンテナを初期化するときに
    `manifest unknown`や`not found`でイメージのpullが失敗する)。run全体のジョブを
    再実行する(`--failed`を付けない`gh run rerun <run-id>`)と、`ci-image`がイメージを
    ビルドし直す。ジョブがタグでイメージを指定するようになる前のrunは、まだdigestで
    指定しているので、これもrun全体のジョブを再実行する。

  削除に失敗しても警告になるだけで、runは失敗しない。
- イメージが無く、pushもできないとき(packagesに書き込めないトークンで動く、
  forkからのpull requestなど)は、ジョブはベースのイメージで動き、
  パッケージを自分でインストールする。イメージを導入する前と同じ動作になる。
  `test-all.yml`のジョブは`install-deps.sh`を実行し、`windows-generate-test-scripts.yml`は
  テストスクリプトの生成に要る数個のパッケージだけをインストールし、`static-analysis.yml`の
  ジョブは`almalinux:9`で`static-analysis/install-deps.sh`を実行する。

パッケージを追加するときは、ジョブが使うイメージの`install-deps.sh`を変更する
(静的解析は`static-analysis.yml`ではなく`static-analysis/install-deps.sh`)。
次のCIの実行で新しいイメージが作られる。
