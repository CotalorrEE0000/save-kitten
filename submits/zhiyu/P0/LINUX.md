# Linux 与工具链自检

- 内核和发行版的区别（一句话），加两个发行版名字：
  内核 ： 跟硬件打交道的核心程序；
  发行版 ： 内核 + 一套程序 + 包管理器 + 默认壳 + 外观。
  发行版名字：Ubuntu、Debian

- 我读出的一条 ls -l，以及每一列是什么意思：
  -rw-r--r-- 1 alice students 1234 Mar 10 10:00 notes.txt
  -rw-r--r--=属主读写，属组和其他人只读，1=硬链接数，alice=属主，students=属组，1234=字节数，Mar 10 10:00=修改时间，notes.txt=文件名

- 一个 chmod 数字，以及它带来「谁可以做什么」：
  chmod 644 : 属主读写，属组和其他人只读

- 管道 / 重定向 / 短路那句，分别用 PowerShell、cmd.exe、POSIX 壳写一遍：
PowerShell
  PS E:\GIT\save-kitten\submits\zhiyu\savefmt> ./run_vectors tests/vectors.txt; if ($?) { "passed" } else { "failed" }
ok   line 2: 0  (14 bytes in)
ok   line 3: 0  (12 bytes in)
ok   line 4: 0  (13 bytes in)
ok   line 5: 1  (12 bytes in)
ok   line 6: 2  (12 bytes in)
ok   line 7: 3  (13 bytes in)
ok   line 8: 3  (4 bytes in)
ok   line 9: 3  (6 bytes in)
ok   line 10: 3  (14 bytes in)
ok   line 11: 0  (12 bytes in)
10/10 vectors passed
passed

	cmd.exe
	E:\GIT\save-kitten\submits\zhiyu\savefmt>run_vectors tests\vectors.txt && echo passed || echo failed
ok   line 2: 0  (14 bytes in)
ok   line 3: 0  (12 bytes in)
ok   line 4: 0  (13 bytes in)
ok   line 5: 1  (12 bytes in)
ok   line 6: 2  (12 bytes in)
ok   line 7: 3  (13 bytes in)
ok   line 8: 3  (4 bytes in)
ok   line 9: 3  (6 bytes in)
ok   line 10: 3  (14 bytes in)
ok   line 11: 0  (12 bytes in)

	10/10 vectors passed
	passed



- pip 在 Windows 上装到哪，venv 是干嘛的：
  Windows 上 pip install <包> 装进你运行它的那个 Python，常在 %APPDATA%\Python\PythonXX\site-packages（或该安装自己的 site-packages）里
  
  venv 是项目本地 Python 环境（python3 -m venv .venv），装进 .venv/，不碰系统，Linux 上系统 Python 归包管理器管，通常使用venv

- 一个 "command not found"，一个 "Permission denied"，各自是哪一层在说：
  "command not found" ： 壳层（shell）：PATH 里找不到这个名字
  "Permission denied" ： 文件系统/权限层：文件存在但没有 x（脚本）或 r/x（目录）

- 一件事在两个壳之间表现不同，以及我的解释：
  在 PowerShell 里，$? 是布尔变量， 表示上一条命令是否成功，而$LASTEXITCODE是退出代码
  在 POSIX 壳（Linux）里，同样的功能要写成 echo $?
  它们逻辑完全一样，只是默认的语法变了

- （可选）我装 WSL 了吗？装了贴 uname -a；没装写为什么跳过：
  现在的阶段用不上，以后有需要在装

- 本课程的提交信息格式：
  submit(提交的文件夹): 做了什么事情

- 真实社区里的写法，留作样例（不是这次要交的格式）：
  docs: add Linux and toolchain check

- 本次提交信息（按课程格式写自己的，不要照抄样例）：
  submit(p0): finish 3-x4-linux-and-toolchain

- 这一页之前我以为……，现在我知道……：
  以前我以为一个文件能不能运行是看它的扩展名（比如 .exe），现在我知道在 Linux 里是看它的权限位（x 位），没有 x 权限就会报 "Permission denied"

- git status 里不是我写的条目（无，或写具体名字）：
  无

- 我按哪条规矩排除了什么（贴进合并请求描述）：
  按之前的规则排除了.gitignore, .idea/ .vscode/ 缓存、生成物、编辑器目录样例存档文  件，以及任何由程序生成出来的字节, submits/<handle>/ 以外的任何文件