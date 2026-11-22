# 不要提交的系统文件 / System Files We Do Not Commit

> 本项目所有成员必读，Windows 和 Mac 都适用。
> Required reading for all team members, on both Windows and Mac.

## 一句话 / In one line

**下面这些文件由操作系统或编辑器自动生成，和我们的代码无关，不能提交到仓库。**
**The files below are generated automatically by the operating system or editor. They are not part of our code and must never be committed.**

它们删了也会自动重新出现，所以正确做法是**让 Git 忽略它们**，不是手动删除。仓库里的 `.gitignore` 已经写好了，每个人只需按第 3 节检查一次。
They come back even if you delete them, so the fix is to **make Git ignore them**, not to delete them by hand. The repo's `.gitignore` already handles this; each member only needs to do the one-time check in Section 3.

---

## 1. 文件清单 / The list

### Mac

| 文件 / File | 是什么 / What it is |
| --- | --- |
| `.DS_Store` | 访达（Finder）记录文件夹显示设置的文件，每个文件夹里都可能有 / Finder's folder view settings, can appear in every folder |
| `._*`（以 `._` 开头的文件 / files starting with `._`） | Mac 复制文件到 U 盘或网络盘时生成的附加信息 / Extra metadata Mac creates when copying to USB or network drives |
| `__MACOSX/` | 解压 Mac 打包的 zip 时出现的文件夹 / Folder that appears when unzipping a zip made on a Mac |
| `.Spotlight-V100/`、`.Trashes/`、`.fseventsd/` | 搜索索引、废纸篓、文件系统记录 / Search index, trash and file-system logs |

### Windows

| 文件 / File | 是什么 / What it is |
| --- | --- |
| `Thumbs.db`、`ehthumbs.db` | 资源管理器的缩略图缓存 / File Explorer thumbnail cache |
| `desktop.ini` | 文件夹图标和显示设置 / Folder icon and view settings |
| `$RECYCLE.BIN/` | 回收站 / Recycle Bin |
| `*.lnk` | 快捷方式 / Shortcuts |

### 编辑器 / Editors

| 文件 / File | 是什么 / What it is |
| --- | --- |
| `.vscode/` | VS Code 的个人设置 / VS Code personal settings |
| `.idea/` | CLion / JetBrains 的个人设置 / CLion / JetBrains personal settings |
| `*.swp`、`*~` | 编辑器临时文件 / Editor temporary files |

### C 编译产物 / C build output

| 文件 / File | 是什么 / What it is |
| --- | --- |
| `*.o`、`*.obj` | 编译中间文件 / Object files |
| `*.out`、`a.out`、`*.exe` | 编译出的可执行程序，每个人自己编译即可 / Compiled programs; everyone builds their own |

---

## 2. 为什么不能提交 / Why not commit them

1. **冲突 / Conflicts**：每台电脑都会自动改写它们，pull / push 时会出现无意义的 `CONFLICT`。Every computer rewrites them, causing pointless merge conflicts.
2. **干扰 / Noise**：真正的代码改动被淹没在一堆系统文件里。Real code changes get buried.
3. **跨系统没用 / Useless across systems**：Mac 的文件对 Windows 没用，反过来也一样。Mac files are useless on Windows, and vice versa.
4. **编译产物因电脑而异 / Build output differs per machine**：Mac 编译出的程序在 Windows 上不能运行。A program compiled on Mac does not run on Windows.

---

## 3. 每个成员要做的事（只做一次）/ What each member does (once)

### 第 1 步：确认仓库里有 `.gitignore` / Step 1: Check the repo has `.gitignore`

在项目文件夹里运行 / In the project folder, run:

```
ls -a
```

能看到 `.gitignore` 就对了（Windows 用 PowerShell 运行 `ls -Force`）。
You should see `.gitignore` (on Windows PowerShell, use `ls -Force`).

### 第 2 步：检查有没有系统文件已经被提交 / Step 2: Check nothing was already committed

```
git status
```

列表里不应该出现第 1 节中的任何文件。如果某个文件**已经被提交过**，加进 `.gitignore` 也没用，要先取消跟踪（以 `.DS_Store` 为例）：
None of the files in Section 1 should appear. If one **was already committed**, `.gitignore` alone won't stop it; untrack it first (example: `.DS_Store`):

```
git rm --cached .DS_Store
git commit -m "stop tracking .DS_Store"
git push
```

`--cached` 只是让 Git 不再跟踪，**不会删除**你电脑上的文件。
`--cached` only stops tracking; it **does not delete** the file from your computer.

### 第 3 步：提交前先看一眼 / Step 3: Look before you commit

每次 `git add` 之后、`git commit` 之前，运行 `git status`，确认只有自己改过的代码文件。
After every `git add` and before `git commit`, run `git status` and make sure only your own code changes are listed.

---

## 4. 本项目的 `.gitignore` / Our `.gitignore`

把下面内容保存为项目根目录下的 `.gitignore` 文件（只需一位成员提交，其他人 pull 即可）。
Save this as `.gitignore` in the project root (one member commits it; everyone else just pulls).

```
# ===== Mac =====
.DS_Store
._*
__MACOSX/
.Spotlight-V100/
.Trashes/
.fseventsd/

# ===== Windows =====
Thumbs.db
ehthumbs.db
desktop.ini
$RECYCLE.BIN/
*.lnk

# ===== Editors =====
.vscode/
.idea/
*.swp
*~

# ===== C build output =====
*.o
*.obj
*.out
a.out
*.exe
```

**读法 / How to read it**：`#` 开头是注释；`*` 是通配符，`*.o` 表示所有以 `.o` 结尾的文件；以 `/` 结尾表示整个文件夹。
`#` starts a comment; `*` is a wildcard (`*.o` = every file ending in `.o`); a trailing `/` means a whole folder.

---

## 5. 可选：只对自己电脑生效的全局设置 / Optional: global setting for your own computer

除了仓库里的 `.gitignore`，还可以设置一次全局忽略，对自己电脑上的**所有**仓库生效。
Besides the repo's `.gitignore`, you can set a global ignore once; it applies to **all** repos on your computer.

Mac：

```
echo ".DS_Store" >> ~/.gitignore_global
git config --global core.excludesfile ~/.gitignore_global
```

Windows（PowerShell）：

```
Add-Content $HOME\.gitignore_global "Thumbs.db`ndesktop.ini"
git config --global core.excludesfile "$HOME\.gitignore_global"
```

全局设置只管你自己，**不能代替**仓库里的 `.gitignore`。
The global setting only covers you; it **does not replace** the repo's `.gitignore`.