# Algo Problem Set · Set 3: Boundaries and Binary Search

> Set 3 assumes Set 2 is submitted — at least its first two sections. Nothing here needs a new data structure: one sorted array, two indices, and a loop that cuts the range in half. What is new is that **the loop has to still be right at the moment it stops**, and that is a claim you write down before the code, not after it.
>
> Problems are ordered **by difficulty, not by problem number**. The right column gives the tier and what the problem practices. Tiers are relative inside this set, not LeetCode difficulty scores.
>
> **This set covers three things**: the loop that halves a range, the boundary that decides which half holds the answer, and a search space that is not an array at all.

> **算法题单 · 第三组：边界与二分**
>
> 第三组默认第二组已经交上来，至少前两节收口。这一组不引入新数据结构：一个有序数组、两个下标、一个把区间对半砍的循环。新的是——**循环停下那一刻还得是对的**，而这个「对」得在写代码之前写下来，不是写完再补一句。
>
> 题目**按由易到难排，不按题号**，右侧是难度档和练点。档位是这一组内部的相对次序，不抄力扣难度分。
>
> 这一组只覆盖三件事：把区间折半的那个循环、决定答案落在哪半边的边界、以及一个根本不在数组里的搜索空间。

---

## 1. The Loop That Halves

> **Why these two first**: 704 is the shape with nothing else in it — a sorted array, one target, one loop. 35 asks that same loop a different question: not "is it there" but "where would it go". Once you see that one loop answers both, the loop stops being a trick and becomes a tool.
>
> **A new line from this set on.** Every problem now gets a fourth line before the code: the **loop invariant**, one sentence, written as `at the top of every iteration, the answer is inside [lo, hi]`. If you cannot write it, you are guessing at `mid - 1` versus `mid`, and nothing will tell you you guessed wrong — the program just returns the neighbouring index.
>
> **The one arithmetic trap.** `mid = (lo + hi) / 2` overflows `int` when both ends are large, `mid` turns negative, and the program indexes outside the array. Write `mid = lo + (hi - lo) / 2`. This is not a style preference: `lo + hi` is signed overflow, which Lesson 5 already filed under "the standard says nothing".

|                                                            |                        |                                                                             |
| ---------------------------------------------------------- | ---------------------- | --------------------------------------------------------------------------- |
| [704](https://leetcode.cn/problems/binary-search/)         | Binary Search          | Starter · one invariant, one loop, `[lo, hi]` closed at both ends           |
| [35](https://leetcode.cn/problems/search-insert-position/) | Search Insert Position | Basic · the same loop; the answer is where `lo` lands when nothing is found |

> **【Common point】** With both ends closed: `while (lo <= hi)`, and whichever half is discarded moves by `mid - 1` or `mid + 1`. One invariant covers both problems — *the answer, if it exists, is always inside `[lo, hi]`* — and 35 is only asking what that sentence means when the answer does not exist.

> **为什么这两道开篇**：704 是这条循环里什么都没装的形状——有序数组、一个目标、一个循环。35 拿同一个循环问另一个问题：不是「在不在」，是「该放哪儿」。看出一个循环能答两道题之后，这个循环就从技巧变成了工具。
>
> **从这一组起多一行。** 每题动笔前写第四行：**循环不变式**，一句话，写成 `每轮开始时，答案一定在 [lo, hi] 里`。写不出来，说明你在猜 `mid - 1` 还是 `mid`；而且猜错了没人会告诉你——程序只会返回隔壁那个下标。
>
> **唯一的算术坑。** `mid = (lo + hi) / 2` 在两端都很大时会溢出 `int`，`mid` 变成负数，然后你的程序去数组外面取值。写成 `mid = lo + (hi - lo) / 2`。这不是风格问题：`lo + hi` 是有符号溢出，第五讲已经把它归到「标准什么都没说」那一类里了。

|                                                            |        |                                  |
| ---------------------------------------------------------- | ------ | -------------------------------- |
| [704](https://leetcode.cn/problems/binary-search/)         | 二分查找   | 入门 · 一条不变式、一个循环，`[lo, hi]` 两端都闭  |
| [35](https://leetcode.cn/problems/search-insert-position/) | 搜索插入位置 | 基础 · 同一个循环；找不到时 `lo` 落在哪儿，答案就在哪儿 |

> 【共同点】两端都闭的版本：`while (lo <= hi)`，被丢掉的那半边靠 `mid - 1` 或 `mid + 1` 让出去。一条不变式管两道题——*答案如果存在，始终在 `[lo, hi]` 里*——而 35 只是问：答案不存在时，这句话还算不算数。

---

## 2. The Boundary Decides

> **Why this is the anchor of the set**: in 704 the array tells you whether you found it. Here nothing tells you anything. `isBadVersion` answers yes or no, and the thing you are searching for is the **first position where the answer turns from no to yes**. There is no `nums[mid] == target` to catch; there is only a predicate that is `false` for a while and then `true` forever.
>
> Three details carry the whole problem, and all three are why this one is the anchor:
>
> 1. `hi = mid`, not `hi = mid - 1` — `mid` itself may be the answer, so it must stay inside the range.
> 2. `while (lo < hi)` ends with `lo == hi`, and that single index is the answer. Use `<=` here and you will either run past it or loop forever.
> 3. `mid` must be `lo + (hi - lo) / 2` — here `lo + hi` really does overflow, because `n` can be `2^31 - 1`.
>
> If you write the invariant for this one, it reads: *at the top of every iteration, the first bad version is inside `[lo, hi]`.*

|                                                        |                   |                                                                                                      |
| ------------------------------------------------------ | ----------------- | ---------------------------------------------------------------------------------------------------- |
| [278](https://leetcode.cn/problems/first-bad-version/) | First Bad Version | Advanced · predicate instead of array; `hi = mid`; invariant decides whether the loop is `<` or `<=` |

> **【Common point】** 704 searches for a **value**; this searches for a **transition**. Same halving, different question — and the day you can say which of the two you are doing, you will stop writing `mid - 1` by reflex.

> **为什么这是本组的锚点**：704 里数组会告诉你找没找到，这里什么都没告诉你。`isBadVersion` 只答是与否，而你要找的是**答案从「否」翻成「是」的第一个位置**。没有 `nums[mid] == target` 可以抓，只有一个「先一段 false、然后永远 true」的判据。
>
> 三个细节撑起整道题，也是它当锚点的原因：
>
> 1. `hi = mid`，不是 `hi = mid - 1`——`mid` 自己就可能是答案，不能把它丢掉；
> 2. `while (lo < hi)`，停下时 `lo == hi`，这一个下标就是答案。这里写成 `<=`，要么冲过头，要么死循环；
> 3. `mid` 必须是 `lo + (hi - lo) / 2`——这道题的 `lo + hi` 是真会溢出，因为 `n` 可以是 `2^31 - 1`。
>
> 这道题的不变式写出来是：*每轮开始时，第一个坏版本一定在 `[lo, hi]` 里。*

|                                                        |          |                                              |
| ------------------------------------------------------ | -------- | -------------------------------------------- |
| [278](https://leetcode.cn/problems/first-bad-version/) | 第一个错误的版本 | 进阶 · 判据代替数组；`hi = mid`；靠不变式决定循环写 `<` 还是 `<=` |

> 【共同点】704 找的是一个**值**，这道找的是一次**翻转**。同样的折半，不同的问题——哪天你能说清自己在做哪一种，`mid - 1` 就不会再靠肌肉记忆写出来。

---

## 3. Two Ends of One Range

> **Why this follows 278**: §2 finds one edge. A range has two, and the second one is not the mirror image of the first — the right edge is "the last position where the predicate is still true", which is a different loop with a different invariant. Running §2 twice, once asking for the left edge and once for the right, is the exercise. If you copy-paste one loop and flip a comparison, you will get an off-by-one that only shows up when the target appears exactly once.
>
> This is also the first problem in the set that makes you **return memory**: the answer is an `int*` of length two, so somebody has to `malloc` it and set `*returnSize`. Everything Lesson 5 said about who frees what applies here — and a wrong `returnSize` is the same class of bug as a length field that lies.

|                                                                                             |                              |                                                                                                 |
| ------------------------------------------------------------------------------------------- | ---------------------------- | ----------------------------------------------------------------------------------------------- |
| [34](https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/) | Find First and Last Position | Advanced · run the §2 loop twice; two invariants, not one; `malloc` the pair, set `*returnSize` |

> **【Common point】** Left edge: `lo` moves past `mid` when `nums[mid] < target`; right edge: `lo` moves past `mid` when `nums[mid] <= target`, and the answer is `lo - 1`. The one character that changes is `<=`, and that single character is the whole difference between the two invariants.

> **为什么接在 278 后面**：第 2 节找的是一条边。一段区间有两条，而第二条不是第一条的镜像——右边界是「判据仍然成立的最后一个位置」，是另一个循环、另一条不变式。把第 2 节跑两遍，一遍要左边界、一遍要右边界，这就是练习。如果复制一份循环只把比较符号反过来，你会得到一个只在目标恰好出现一次时才暴露的差一错误。
>
> 这也是本组第一道要**把内存交出去**的题：答案是长度 2 的 `int*`，得有人 `malloc`，还得设 `*returnSize`。第五讲关于「谁申请、谁释放」的话在这儿全部适用——而 `returnSize` 写错，和长度字段撒谎是同一种 bug。

|                                                                                             |                       |                                                           |
| ------------------------------------------------------------------------------------------- | --------------------- | --------------------------------------------------------- |
| [34](https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/) | 在排序数组中查找元素的第一个和最后一个位置 | 进阶 · 把第 2 节的循环跑两遍；两条不变式，不是一条；`malloc` 那一对，设 `*returnSize` |

> 【共同点】左边界：`nums[mid] < target` 时 `lo` 越过 `mid`；右边界：`nums[mid] <= target` 时 `lo` 越过 `mid`，答案是 `lo - 1`。只差一个 `<=`，而这一个字符就是两条不变式的全部差别。

---

## 4. When the Answer Is Not in the Array

> **Why last**: everything above searched an array. Here there is no array — the range is `[0, x]`, the predicate is `mid * mid <= x`, and the loop is the same one you have been writing all set. That is the point of the section: binary search is not a way to walk an array, it is a way to **cut a range that has one switch in it**, and the range can be numbers you never stored anywhere.
>
> **The trap moves**: `mid * mid` overflows `int` long before `x` does. Write the comparison as `mid <= x / mid`, not `mid * mid <= x`. Same overflow lesson as §1, one layer out.
>
> The optional problem is the same idea with a friendlier story: instead of searching for a value, search for **the smallest speed that finishes in time**. Do it if the first four felt mechanical — it is the shape that shows up in real work most often.

|                                                          |                                  |                                                                                   |
| -------------------------------------------------------- | -------------------------------- | --------------------------------------------------------------------------------- |
| [69](https://leetcode.cn/problems/sqrtx/)                | Sqrt(x)                          | Advanced · search `[0, x]` for the largest `mid` with `mid <= x / mid`; no floats |
| [875](https://leetcode.cn/problems/koko-eating-bananas/) | Koko Eating Bananas *(optional)* | Extension · the range is speeds, not indices; the predicate sums the hours        |


> **【Common point】** Same loop, three different things being searched: a value (704), a transition (278), an answer space (69). The invariant is always the same sentence with one word swapped — *the answer is inside `[lo, hi]`* — and that is why this pattern survives every problem you will meet later.

> **为什么放最后**：前面所有题都在搜一个数组。这里没有数组——区间是 `[0, x]`，判据是 `mid * mid <= x`，循环还是你这一组一直在写的那个。这就是这一节的意义：二分不是「走数组的办法」，是**在一个只有一个开关的区间上砍半**的办法，而那个区间可以是你从来没存下来过的数。
>
> **坑也跟着挪了**：`mid * mid` 比 `x` 早得多就溢出 `int`。比较写成 `mid <= x / mid`，不要写 `mid * mid <= x`。和第 1 节同一个溢出课，往外一层。
>
> 可选那道是同一个想法换了个好听的故事：不搜值，搜**能在时限内吃完的最小速度**。前四道觉得机械就做它——这个形状在真实工作里出现得最多。

|                                                          |             |                                                     |
| -------------------------------------------------------- | ----------- | --------------------------------------------------- |
| [69](https://leetcode.cn/problems/sqrtx/)                | x 的平方根      | 进阶 · 在 `[0, x]` 上找最大的 `mid` 使 `mid <= x / mid`；不用浮点 |
| [875](https://leetcode.cn/problems/koko-eating-bananas/) | 爱吃香蕉的珂珂（可选） | 扩展 · 区间是速度不是下标；判据要把小时数加出来                           |

> 【共同点】同一个循环，搜的东西换了三次：一个值（704）、一次翻转（278）、一个答案空间（69）。不变式永远是同一句话换一个词——*答案在 `[lo, hi]` 里*——所以这个形状能撑过你后面遇到的每一道题。

---

## 5. How to Use This Set

> - Any order, but work through the whole set before submitting. **No clock, no due date, no week to beat.**
> - Before any code, think **four** lines now: **idea** (plain words), **complexity** (time / space, big-O is enough), **edge cases** (the value that actually collides — `lo` and `hi` adjacent, `n == 1`, the target appearing exactly once), and **invariant** (one sentence, the form given in §1).
> - "Watch the boundaries" is not an edge case. Write the number that collides: `lo = 3, hi = 4` and what your loop does on that pair.
> - Keep an **honest status line** for each problem. `tried, returns the right edge on the left side` is worth more than a copied `AC`.
> - Write yours first, then read the C reference solutions.
> - Hand in one source file for each task, `submits/<handle>/algo/Txx.c`; every other rule from Lessons 1–3 still applies. Commit type stays `submit(algo): ...` as in Set 1.
> - Before you call a problem done, answer out loud: what are `lo` and `hi` when the loop stops? Why `<` here and `<=` there? Can `mid` overflow in this problem?

> **怎么用好这一组**
>
> - 顺序随意，提交前整组过一遍；**不计时、不设截止、不排到周**。
> - 每题动笔前想**四行**：**思路**（大白话）、**复杂度**（时间 / 空间，大 O 就够）、**边界**（真正会撞的那个值——`lo` 和 `hi` 相邻、`n == 1`、目标恰好只出现一次）、**不变式**（一句话，用第 1 节给的那个句式）。
> - 「注意边界」不算边界。写出会撞的那个数：`lo = 3, hi = 4` 时你的循环到底怎么走。
> - 每题留一行**真实的状态**。`试了，左半边返回的却是右边界` 比抄来的 `AC` 值钱。
> - 先写自己的，再看参考题解。
> - 每道题交一个解决 `submits/<handle>/algo/Txxx.c`，其余规矩同前三讲；提交类型仍用第一组说明的 `submit(algo): ...`。
> - 说这道题做完之前，先脱稿答三句：循环停下时 `lo` 和 `hi` 各是什么？为什么这里是 `<` 那里是 `<=`？这道题的 `mid` 会不会溢出？
