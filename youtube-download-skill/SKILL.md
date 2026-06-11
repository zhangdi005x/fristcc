---
name: youtube-download
description: 自动下载 YouTube 视频（包括 Shorts）到指定文件夹
trigger: 当用户提供 YouTube 视频链接并要求下载时触发
---

# YouTube Download Skill

自动下载 YouTube 视频到用户指定的文件夹。

## 使用方式

用户提供 YouTube 链接时自动触发，例如：
- "下载这个视频 https://www.youtube.com/shorts/xxx 到 xxx 文件夹"
- "帮我下载 https://youtu.be/xxx"

## 完整流程

### 第一步：检查依赖

运行以下命令检查 yt-dlp 和 ffmpeg：

```bash
which yt-dlp 2>/dev/null || echo "yt-dlp not found"
which ffmpeg 2>/dev/null || echo "ffmpeg not found"
which node 2>/dev/null || echo "node not found"
```

**安装缺失依赖：**

```bash
# 安装 yt-dlp（如果缺失）
pip install -U "yt-dlp[default]" --pre

# 安装 ffmpeg（如果缺失）
conda install -y ffmpeg -c conda-forge
# 或者
pip install ffmpeg-python
```

### 第二步：查找 Cookies 文件

YouTube 需要登录验证。在目标文件夹及常见位置查找 cookies 文件：

```bash
# 查找 cookies 文件
find "$TARGET_DIR" -name "*cookies*" -o -name "*.txt" 2>/dev/null
find "$HOME/Downloads" -name "*cookies*" 2>/dev/null
find "$HOME/Desktop" -name "*cookies*" 2>/dev/null
```

**如果找到 cookies 文件：** 使用 `--cookies` 参数
**如果没有找到：** 尝试从浏览器提取 `--cookies-from-browser chrome`

### 第三步：下载视频

使用以下命令下载：

```bash
yt-dlp \
  --cookies "$COOKIES_FILE" \
  --js-runtimes node \
  -o "$TARGET_DIR/%(title)s.%(ext)s" \
  "$VIDEO_URL"
```

**参数说明：**
- `--cookies`: cookies 文件路径
- `--js-runtimes node`: 使用 Node.js 解决签名验证（必须）
- `-o`: 输出路径和文件名模板
- `$VIDEO_URL`: 用户提供的 YouTube 链接

**如果没有 cookies 文件但有浏览器：**
```bash
yt-dlp \
  --cookies-from-browser chrome \
  --js-runtimes node \
  -o "$TARGET_DIR/%(title)s.%(ext)s" \
  "$VIDEO_URL"
```

### 第四步：修复视频（如需要）

如果下载时出现 "MPEG-TS in MP4 container" 或 "malformed AAC timestamps" 警告：

```bash
ffmpeg -i "$VIDEO_FILE" -c copy -movflags +faststart "$FIXED_VIDEO_FILE"
```

或者删除原文件后重新用 ffmpeg 下载：
```bash
yt-dlp \
  --cookies "$COOKIES_FILE" \
  --js-runtimes node \
  --merge-output-format mp4 \
  -o "$TARGET_DIR/%(title)s.%(ext)s" \
  "$VIDEO_URL"
```

### 第五步：验证输出

```bash
ls -lh "$TARGET_DIR"/*.mp4 2>/dev/null
```

向用户报告：文件名、大小、位置。

## 常见问题处理

### 1. Chrome DPAPI 解密失败
**症状：** `ERROR: Failed to decrypt with DPAPI`
**解决：** 
- 安装浏览器扩展 [Get cookies.txt LOCALLY](https://chromewebstore.google.com/detail/get-cookiestxt-locally/cclelndahbckbenkjhflpdbgdldlbecc)
- 访问 YouTube 并登录
- 导出 cookies 保存为 `cookies.txt`
- 放到目标文件夹中

### 2. 签名验证失败
**症状：** `Signature solving failed`
**解决：** 确保使用 `--js-runtimes node` 参数

### 3. 被识别为机器人
**症状：** `Sign in to confirm you're not a bot`
**解决：** 必须提供有效的 cookies 文件

## 依赖要求

| 工具 | 用途 | 安装命令 |
|------|------|----------|
| yt-dlp | YouTube 下载器 | `pip install -U "yt-dlp[default]" --pre` |
| ffmpeg | 视频修复/合并 | `conda install -y ffmpeg -c conda-forge` |
| Node.js | JS 签名解析 | 系统安装或 `nvm install node` |

## 示例对话

**用户：** 下载这个视频 https://www.youtube.com/shorts/sHbrIcKlois 到 geniuze 文件夹

**助手执行：**
1. 检查依赖 → 安装缺失工具
2. 查找 cookies → 使用 geniuze/www.youtube.com_cookies.txt
3. 下载 → `yt-dlp --cookies cookies.txt --js-runtimes node -o geniuze/%(title)s.%(ext)s URL`
4. 验证 → 报告文件信息

## 注意事项

- Cookies 文件会过期，需要定期更新
- 某些视频可能有地区限制
- 大文件下载可能需要较长时间
- 建议安装 ffmpeg 以获得最佳视频质量
