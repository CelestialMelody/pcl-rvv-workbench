# PCL 副本里的基线与候选补丁

共享 Make 规则以 `--source` 指定只读 PCL 源树，按 `--copy` 列表复制已经存在的文件。脚本在临时目录用 `--dry-run` 检查 `--base` 的正向和反向应用。`--fuzz=0` 要求补丁的上下文行全部匹配。正向可应用时，输入已经在基线。反向可应用时，临时副本先还原到基线。两边都无法匹配时停止构建，`prepare-pcl-overlay.log` 保存检查诊断。[脚本源码](../../../../util/mk/prepare_pcl_overlay.py) · [Make 调用](../../mk/pcl-overlay.mk.md)

基线就绪后，按 `--patch` 顺序接入候选。全部补丁应用成功且 `--file` 列出的结果齐全时，才将文件写到 `--output`。建库、验证和测量仍由各主题入口负责。
