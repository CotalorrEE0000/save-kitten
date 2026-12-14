# Conformance 与 Fuzz 自检

## 向量

- 一共几条，覆盖了哪些错误码：
  一共十条
  覆盖了： SVF_OK (0)、SVF_ERR_MAGIC (1)、SVF_ERR_VER (2)、SVF_ERR_TRUNC (3)

- 四个边界用例，各自的期望码：
  长度字段为0 期望码：0
  长度恰好匹配剩余字节，期望码 0
  长度比剩余字节大 1，期望码 3
  文件刚好只有头部大小，期望码 0

- `./run_vectors tests/vectors.txt` 的输出，原样：
ok   line 2: 0  (14 bytes in)  name_hex=4B74
ok   line 3: 0  (12 bytes in)  name_hex=
ok   line 4: 0  (13 bytes in)  name_hex=41
ok   line 5: 1  (12 bytes in)
ok   line 6: 2  (12 bytes in)
ok   line 7: 3  (13 bytes in)
ok   line 8: 3  (4 bytes in)
ok   line 9: 3  (6 bytes in)
ok   line 10: 3  (14 bytes in)
ok   line 11: 1  (12 bytes in)
ok   line 12: 1  (12 bytes in)
ok   line 13: 3  (11 bytes in)

12/12 vectors passed

## Fuzz

- 正确版本：命令和结果：
  .\fuzz_buggy.exe out seeds -runs=20000 -seed=1000 -max_len=64 -artifact_prefix=crash-
```
......
INFO:        0 files found in out
INFO:        1 files found in seeds
INFO: seed corpus: files: 1 min: 14b max: 14b total: 14b rss: 34Mb
#2      INITED cov: 9 ft: 9 corp: 1/14b exec/s: 0 rss: 35Mb
......
#20000  DONE   cov: 18 ft: 18 corp: 8/87b lim: 64 exec/s: 0 rss: 37Mb
......
Done 20000 runs in 0 second(s)
```
- 坏版本：你改了什么，以及报告的前四行：
  我添加了 -DALLOC_FIRST 宏，在检查剩余可用大小之前，就分配内存并调用了 memcpy，从而导致了缓冲区溢出
  ```
  ==12476==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x12468dba133e at pc 0x7ff98f35ac6c bp 0x00c81259e5a0 sp 0x00c81259e5e8
READ of size 513 at 0x12468dba133e thread T0
    #0 0x7ff98f35ac6b  (E:\GIT\save-kitten\submits\zhiyu\savefmt\clang_rt.asan_dynamic-x86_64.dll+0x18004ac6b)
    #1 0x7ff737f63099 in svf_decode E:\GIT\save-kitten\submits\zhiyu\savefmt\src\svf.c:19
```
- artifact 哈希和输入字节（hex）：
  哈希： crash-crash-98060a8479f15129a8c6e4165a737eb864b7ed5d
  字节： 0x5a,0x59,0x55,0x1,0x1,0x3,0x4,0x3,0x2,0x0,0x1,0x2,0x4b,0x74

- 重放命令，以及第二次跑是否拿到同一个哈希：
  .\fuzz_buggy.exe crash-crash-847a3a46de651546e86031c0b643ccc39dc13e36
  第二次跑拿到了同一个哈希

## 提交

- 本课程的提交信息格式：
  submit(提交的文件夹): 做了什么事情

- 真实社区里的写法，留作样例（不是这次要交的格式）：
  feat: add conformance vectors and fuzz harness

- 本次提交信息（按课程格式写自己的，不要照抄样例）：
  submit(zhiyu): finish 6-conformance-vectors-and-fuzzing

- 哪些文件是代码、哪些是证据：
  代码：include/svf.h、src/svf.c、tests/run_vectors.c、fuzz/fuzz_svf.c
  证据：tests/vectors.txt、 seeds/valid_ab、 CONFORMANCE.md

- git status 里不是我写的条目（无，或写具体名字）：
  无

- 我按哪条规矩排除了什么（贴进合并请求描述）：
  按之前的规则排除了.gitignore, .idea/ .vscode/ 缓存、生成物、编辑器目录样例存档文  件，以及任何由程序生成出来的字节, submits/<handle>/ 以外的任何文件