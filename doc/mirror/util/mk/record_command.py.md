# 编译与链接命令记录

## 保存工作目录和参数

- 共享 Make 规则将输出路径和实际编译或链接参数交给 `record_command.py`。程序按当前目录和参数写一行 `cd <working-directory> && <compiler-argv>`，使用 `shlex` 处理 Shell 引用。记录命令时只写文本[^command-record]<sup>,</sup>[^make-build]。
- 在工作台根执行下例会创建示例 `build/command-demo/sample.o.command`，可检查记录是否保留了编译选项与路径。`sample.cc` 在写记录时可以尚不存在。

```bash
python3 util/mk/record_command.py --output build/command-demo/sample.o.command \
  -- cc -O3 -c sample.cc -o sample.o
```

## 比较已有记录

- `main()` 将计算出的文本和记录文件全文对比。下列分支使内容相同的记录留在原处，保留时间戳。内容变化时先写同目录的临时文件，再替换记录，Make 由新时间戳判断是否重编或重新链接[^command-record]<sup>,</sup>[^make-tutorial]。

```python
    if args.check:
        return 0 if unchanged else 1
    if unchanged:
        return 0
```

- 写完示例记录后，在同一目录执行以下检查。命令和工作目录匹配时返回 0。任一参数改变、内容不可读或文件缺失时返回 1。检查只读记录。Make 用这个结果决定是否载入旧的 `.d` 头文件依赖[^command-record]<sup>,</sup>[^make-build]。

```bash
python3 util/mk/record_command.py --check --output build/command-demo/sample.o.command \
  -- cc -O3 -c sample.cc -o sample.o
```

## 参考资料

[^command-record]: [命令文本生成、比较和替换](../../../../util/mk/record_command.py)
[^make-build]: [构建中的命令记录与头依赖](../../mk/topic.mk.md#检查与增量构建)
[^make-tutorial]: [按对象跟踪命令及链接集合](../../../topic/topic-make/tutorial.md#命令记录与链接集合)
