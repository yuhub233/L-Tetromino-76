# 76 块 L 形四格砖的平衡铺法

**[在线点选 76 块砖](https://yuhub233.github.io/L-Tetromino-76/?lang=zh)** · [自动核验记录](https://github.com/yuhub233/L-Tetromino-76/actions/workflows/check.yml) · [正式版本](https://github.com/yuhub233/L-Tetromino-76/releases)

[English](README.md) · **简体中文**　|　[研究笔记](notes/RESULT.zh-CN.md) · [逐格编号](data/grid.txt) · [复算指南](search/README.md)

能否用少于 144 块相同的 L 形四格砖铺满一个长方形，让一半的砖各有 4 个邻居，另一半各有 6 个？**可以。下图用 76 块砖铺满了 16 × 19 的长方形。** 整张图不必具有任何对称性。

<p align="center">
  <a href="figures/tiling-zh.png"><img src="figures/tiling-zh.png" width="490" alt="16 列 19 行，共 76 块 L 形砖。绿色砖各有 4 个邻居，橙色砖各有 6 个，两种各 38 块。"></a>
</p>

**离线查看：** 下载 [index.html](index.html)，用浏览器打开即可，离线也能用。点 **1 号**会看到 2、7、8、9 号；点 **38 号**会看到 30、32、40、41、46、47 号。按 **Esc** 恢复全图。页面右上角可以切换中英文。

## 两个结论，分别怎样验证？

1. **76 块确实可行。** 每块砖可以旋转或翻面。两块砖只要共用一条单位边就算相邻；共用多条仍然只算一对，碰角不算。[编号矩阵](data/grid.txt)中，4 邻砖和 6 邻砖各 38 块，共有 (38 × 4 + 38 × 6) ÷ 2 = **190 对邻居**。只验证这一张图，就能回答原追问。
2. **76 块是最小值，且不计旋转和镜像只有一种最小铺法。** 这一步依赖计算机穷举。面积更小的 156 种候选尺寸都无解；面积为 304 的 4 种候选尺寸中，只有 16 × 19 可行。它的[四张解图](data/four-grids.txt)彼此可通过整图翻转或旋转得到。两种不同的搜索程序对所有共同检查的尺寸给出了相同的平衡解数量。[查看枚举为何不会漏解](notes/RESULT.zh-CN.md)。

## 轻量复核，不重跑穷举

在仓库根目录使用 Python 3.9 或更高版本，无需安装第三方库：

```sh
python verify.py
python audit.py
```

第一条命令检查每块砖的形状，用两种方法计算邻接关系，结果应与[邻居清单](data/neighbors.txt)一致。第二条还会核对互动网页中的矩阵、四张解图、对称关系、两套搜索记录，以及第二套搜索记下的第一个解。**核对结果文件不等于重新穷举。** 如需从头复算，请看[复算指南](search/README.md)。

## 问题来源与研究说明

- Erich Friedman，[2019 年 11 月的 Math Magic](https://erich-friedman.github.io/mathmagic/1119.html)：研究全等多格骨牌的平衡铺法。
- Zeel Patel，[《The 28 question marks》2026 年 12 月 13 日工作稿](https://gist.github.com/Kapersky1337/37ba671c386670441988cfeb7d9b44cd/7574a7055d451a613e9f63b98c0a0849b38e14e2)，见 **Two squares → Remaining question**。原来的 144 块铺法旋转 90° 后不变。这里取消了这一要求，研究的是不同的最小值问题。

研究、编程、核验和写作使用了 OpenAI 模型的协助。两种程序采用不同的枚举方法，不等于有两位外部同行审稿。本项目不主张首解，也未经过同行评审，欢迎独立复算、纠错与补充更早的文献。

## 引用与许可

建议署名：**L-Tetromino-76 contributors，《76 L tetrominoes in a balanced rectangle》（2026）**。引用计算结果时，请附仓库网址及所核对的提交版本。另见 [CITATION.cff](CITATION.cff)。

**代码：** [MIT](LICENSE)。**原创文字、图表和受保护的数据汇编：** [CC BY 4.0](LICENSES/CC-BY-4.0.txt)。[许可范围与转载示例](NOTICE.md)。
