# 🎯 YouTube Download - 快速参考

## Claude Code 触发语句

```
下载这个视频 https://www.youtube.com/shorts/xxx 到 xxx 文件夹
帮我下载 https://youtu.be/xxx 到 xxx 目录
```

## 命令行快速使用

```bash
# Python（推荐）
python E:/Claude/fristcc/youtube-download-skill/scripts/download.py "URL" "文件夹"

# Windows
E:\Claude\fristcc\youtube-download-skill\scripts\download.bat "URL" "文件夹"

# Linux/Mac
bash E:/Claude/fristcc/youtube-download-skill/scripts/download.sh "URL" "文件夹"
```

## Cookies 文件位置

把 `cookies.txt` 放到目标文件夹即可自动识别！

## 依赖检查清单

- [ ] yt-dlp: `pip install -U "yt-dlp[default]" --pre`
- [ ] Node.js: https://nodejs.org/
- [ ] ffmpeg（可选）: `conda install -y ffmpeg -c conda-forge`

## 一句话总结

> 有链接 + 有 cookies + 有目标文件夹 = 自动下载成功 🎉
