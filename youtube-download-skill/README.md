# 🎬 YouTube Download Skill

自动下载 YouTube 视频（包括 Shorts）到指定文件夹。

## 📁 文件结构

```
youtube-download-skill/
├── SKILL.md              # Claude Code 技能定义
├── README.md             # 本说明文档
└── scripts/
    ├── download.sh       # Linux/Mac 脚本
    ├── download.bat      # Windows 脚本
    └── download.py       # Python 脚本（推荐）
```

## 🚀 使用方法

### 方式一：Claude Code 自动触发

直接对 Claude Code 说：

```
下载这个视频 https://www.youtube.com/shorts/sHbrIcKlois 到 geniuze 文件夹
```

Claude Code 会自动：
1. 检查并安装依赖
2. 查找 cookies 文件
3. 下载视频
4. 修复格式问题（如需要）

### 方式二：命令行手动使用

#### Python 版本（推荐）
```bash
python scripts/download.py <视频链接> <目标文件夹> [--cookies cookies文件]
```

**示例：**
```bash
# 基本用法
python scripts/download.py https://www.youtube.com/shorts/xxx ./videos

# 指定 cookies
python scripts/download.py https://youtu.be/xxx ./videos --cookies cookies.txt
```

#### Windows 批处理版本
```cmd
scripts\download.bat <视频链接> <目标文件夹> [cookies文件]
```

#### Linux/Mac 版本
```bash
chmod +x scripts/download.sh
./scripts/download.sh <视频链接> <目标文件夹> [cookies文件]
```

## 📋 依赖要求

| 工具 | 用途 | 安装命令 |
|------|------|----------|
| **yt-dlp** | YouTube 下载器 | `pip install -U "yt-dlp[default]" --pre` |
| **Node.js** | JS 签名解析 | [下载安装](https://nodejs.org/) |
| **ffmpeg** | 视频修复/合并（可选） | `conda install -y ffmpeg -c conda-forge` |

## 🔑 Cookies 配置

YouTube 需要登录验证，必须提供 cookies 文件。

### 获取 Cookies

1. 安装 Chrome 扩展：[Get cookies.txt LOCALLY](https://chromewebstore.google.com/detail/get-cookiestxt-locally/cclelndahbckbenkjhflpdbgdldlbecc)
2. 访问 [youtube.com](https://www.youtube.com) 并登录
3. 点击扩展图标 → **Export** → 保存为 `cookies.txt`
4. 将文件放到目标文件夹或指定路径

### Cookies 文件命名

脚本会按以下顺序查找：
1. `目标文件夹/www.youtube.com_cookies.txt`
2. `目标文件夹/cookies.txt`
3. `~/Downloads/www.youtube.com_cookies.txt`
4. `~/Downloads/cookies.txt`

## ⚠️ 常见问题

### Q: 下载失败，提示 "Sign in to confirm you're not a bot"
**A:** 需要提供有效的 cookies 文件，参考上面的 Cookies 配置。

### Q: 下载失败，提示 "Failed to decrypt with DPAPI"
**A:** Chrome 新版本加密问题，需要手动导出 cookies：
1. 安装扩展 [Get cookies.txt LOCALLY](https://chromewebstore.google.com/detail/get-cookiestxt-locally/cclelndahbckbenkjhflpdbgdldlbecc)
2. 手动导出 cookies 文件

### Q: 下载失败，提示 "Signature solving failed"
**A:** 确保 Node.js 已安装，并使用 `--js-runtimes node` 参数。

### Q: 视频播放有问题
**A:** 安装 ffmpeg 可以自动修复格式问题。

### Q: Cookies 过期了
**A:** 重新导出 cookies 文件，cookies 通常有效期为几周到几个月。

## 📝 更新日志

### v1.0.0 (2026-06-11)
- 初始版本
- 支持 YouTube 视频和 Shorts 下载
- 自动依赖检查和安装
- 多平台脚本支持（Python/Bash/Batch）

## 📄 许可证

MIT License
