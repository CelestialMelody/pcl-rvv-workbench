# 坐标偏移与间隔

`ReadsShiftedAndGappedCoordinates` 用两种自定义点型检查首坐标位置和字段间隔。[原文件](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_coordinate_offsets.cpp)

```cpp
cloud[1].x = 2.0f;
cloud[16].y = 1.0f;
cloud[80].z = 1.0f;
```

- 81 个点默认坐标为零，附加字段统一为 100。
- 按 `x + 2y + 3z >= 2` 判定，点 1、16 恰好取等号，点 80 位于正侧。
- 误把标签或间隔字段当坐标，会多选其他点。
- 两种布局的整云与乱序重复子集都从原前缀 42 开始比较完整下标。将短子集的五项重复 27 次可触发候选的索引分批。[单项复跑](../../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/test-command.md#坐标前面和中间有附加字段)
