# 本机主题配置模板

## 建立并检查

- 首次配置时，在工作台根复制模板。根 Makefile 后续读取名为 `config/local.mk` 的文件，已有配置可直接编辑。`cp -n` 保留已有副本[^local-template]<sup>,</sup>[^root-make]。

```bash
cp -n config/local.mk.example config/local.mk
```

- 模板开头给出当前 PCL 源码和安装目录。若源码放在工作台内的 `env/pcl/source`，将本机文件中的 `PCL_SOURCE` 设为该相对路径，下一次 Make 调用按工作台根定位源码。交叉工具、依赖安装和其他字段查主题构建配置[^local-template]<sup>,</sup>[^config-fields]。

```makefile
PCL_SOURCE = ../pcl-repos/pcl
PCL_INSTALL = env/pcl/install/rvv
DEPENDENCY_ROOT = env/dependency/install
```

- 保存后从工作台根检查目录、头文件、库和工具。全部有效时显示 `[OK]`，检查失败时显示相关字段[^input-check]。

```bash
make check-config TOPIC=common/rvv-point-kernel
```

- 板卡连接使用已核对主机密钥的 SSH（远程登录）别名或地址。实际地址和机器路径放在本机配置，认证细节由 SSH 配置管理。规模、轮数等采样设置见板卡采样参数[^local-template]<sup>,</sup>[^board-fields]<sup>,</sup>[^ignore-template]。

- 配置独立运行库时，按[板端运行库](../../config/topic-build.md#板端运行库)填写 `BOARD_GLIBC_ROOT` 并运行 `make check-board`。模板默认留空。

## 参考资料

[^local-template]: [本机配置的公共模板](../../../config/local.mk.example)
[^root-make]: [根 Make 入口的配置载入顺序](../Makefile.md#选择主题)
[^config-fields]: [主题构建字段与路径规则](../../config/topic-build.md)
[^input-check]: [构建输入检查及失败判定](../util/mk/check_inputs.py.md)
[^board-fields]: [板卡连接与采样参数](../../config/topic-build.md#板卡采样参数)
[^ignore-template]: [Git 忽略规则模板](../.gitignore.example.md)
