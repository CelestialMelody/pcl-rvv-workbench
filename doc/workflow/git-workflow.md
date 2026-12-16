# Git 分支与提交

本文用于准备可独立审阅的提交、同步源库上游和发布优化分支。Vecorge 通用约定适用于工作台和优化目标仓库，PCL 的分支名与同步命令见后半部分。

## Vecorge 通用约定

### 分支与提交范围

- 维护源库的 fork（派生仓库）时，用各自的分支跟踪上游和承载项目改动。跟踪上游的分支只做快进更新，即沿已有历史向前移动。需要隔离一项工作时，从实际接入的目标分支建短期工作分支，并在名称中写明任务对象。
- 动手前确认当前仓库、分支和已有改动。提交和推送各自按本次任务的授权执行。推送时写明远端和分支名。变基前如需保留原位置，可以建立本地 `backup/` 分支，供核对和恢复。[协作授权](../../AGENTS.vecorge.md#工作规则)
- 一个提交处理一个可独立审阅的目的。公共依赖先于使用它的实现提交。可在旧实现上独立验证的用例可以先提交，依赖新行为的测试随实现提交。确有必要的纯排版整理可单独审阅。
- 按路径暂存，或用 `git add -p` 选取同一文件中的相关改动。提交前复核暂存区、检查本次新增或修改的行是否含行尾空白，并运行受影响的验证。

在准备提交的仓库根目录检查。最后一条显示本次提交将包含的差异。

```bash
git status --short --branch
git diff --cached --check
git diff --cached
```

核对通过后，用 `git commit` 写入标题和所需正文。

### 提交信息

- 沿用目标仓库已有的格式。可采用 `type(scope): summary` 作为默认写法。用 `type` 标明改动目的，用 `scope` 标明主要模块，用简短的动词短语描述改动。没有明确模块时可省略 `scope`。
- 常用类型有 `perf`（性能优化）、`fix`（修复错误）、`feat`（新增能力）、`test`（测试）、`refactor`（重构）、`style`（代码排版）、`docs`（文档）和 `build`（构建）。
- 标题无法讲清动机、行为变化或验证范围时，空一行后在正文补充。原始运行记录随对应的验证材料保留。

PCL 优化分支采用英文标题，模块名使用源码目录中的写法。以下两条分别对应法线平面选点实现和公共点字段读写测试。

```text
perf(sample_consensus): add RVV normal-plane inlier selection
test(common): cover RVV point kernel contracts
```

## PCL 专属约定

### 仓库和主分支

- 工作台仓库保存补丁、测试驱动、测量工具和文档。通过验收的库实现和适合随源码维护的原生测试接入 PCL 源码仓。PCL 源码仓默认位于从工作台根目录计算的 `../pcl-repos/pcl`。[源码位置](../config/topic-build.md) · [补丁工作流程](pcl-patch.md#整理补丁)
- PCL 源码仓的 `upstream` 指向官方仓库 `PointCloudLibrary/pcl`，`origin` 指向项目的 fork。
- 本地 `master` 跟踪 `upstream/master`，用于同步官方源码和提供优化基线。
- 本地 `rvv10` 跟踪 `origin/rvv10`，便于比较本地和 fork 的提交。它通过变基把项目自己的优化提交叠加在更新后的本地 `master` 上。

### 同步上游

1. 在 PCL 源码仓根目录运行 `git status --short --branch`。先保留已有改动，等工作树和暂存区干净后开始同步。
2. 如果 `rvv10` 已发布，变基前抓取 fork，确认本地历史包含远端当前提交。成功时末行打印核对过的完整哈希，发布时用这一个哈希。检查失败时，先对照两侧历史，确认要保留的改动。

   ```bash
   git fetch origin &&
     expected_remote_rvv10=$(git rev-parse --verify refs/remotes/origin/rvv10) &&
     git merge-base --is-ancestor "$expected_remote_rvv10" rvv10 &&
     printf '%s\n' "$expected_remote_rvv10"
   ```

3. 快进更新 `master`，确认它与 `upstream/master` 指向同一个提交，再变基 `rvv10`。如果核对失败，命令停在 `master`，此时可用 `git log --oneline --left-right upstream/master...master` 查看差异。

   ```bash
   git switch master &&
     git pull --ff-only &&
     test "$(git rev-parse master)" = "$(git rev-parse upstream/master)" &&
     git switch rvv10 &&
     git rebase master
   ```

4. 运行 `git rev-list --left-right --count master...rvv10`。左列是只在 `master` 上的提交数，应为零。右列是 `rvv10` 在这个基线上独有的提交数。再用 `git log --oneline master..rvv10` 核对这批优化提交。

### 发布分支

- 本地 `master` 与官方一致后，可用 `git push origin master` 同步 fork 的 `master`。在已发布的 `rvv10` 顶端追加提交时运行 `git push origin rvv10`。两条命令各自更新指定分支。
- 变基会重新生成提交。若 `rvv10` 的旧历史已经发布，普通推送可能报 `non-fast-forward`。核对本地优化提交后，可用下列命令发布。把占位符换成变基前已核对的远端完整哈希。Git 仅在远端仍指向这个提交时替换分支。远端出现新提交时，先核对新增内容再决定如何同步。[^git-push]

```bash
git push --force-with-lease='refs/heads/rvv10:<已核对的远端完整哈希>' origin rvv10
```

- 已完成变基时，可用变基前保留的本地备份核对远端旧提交是否已包含在内，再用 `git range-diff` 对照变基前后的改动。确认远端旧改动都已保留后，用这次核对过的完整哈希执行上面的推送。
- 向 PCL 官方提拉取请求（PR）时，以官方分支为基线，只选取提案涉及的改动，按官方贡献指南整理成易于审阅的逻辑提交。[^pcl-contributing]

## 参考资料

[^git-push]: [Git 推送文档](https://git-scm.com/docs/git-push)

[^pcl-contributing]: [PCL 贡献指南](https://github.com/PointCloudLibrary/pcl/blob/master/CONTRIBUTING.md#checklist)
