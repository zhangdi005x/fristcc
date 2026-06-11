#!/bin/bash
# YouTube Download Script
# Usage: ./download.sh <youtube_url> <target_dir> [cookies_file]

set -e

# 参数检查
if [ $# -lt 2 ]; then
    echo "Usage: $0 <youtube_url> <target_dir> [cookies_file]"
    echo "Example: $0 https://www.youtube.com/shorts/xxx ./videos ./cookies.txt"
    exit 1
fi

VIDEO_URL="$1"
TARGET_DIR="$2"
COOKIES_FILE="$3"

# 颜色输出
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${GREEN}🎬 YouTube Download Script${NC}"
echo "================================"

# 创建目标目录
mkdir -p "$TARGET_DIR"

# 检查 yt-dlp
echo -e "${YELLOW}📦 检查依赖...${NC}"
if ! command -v yt-dlp &> /dev/null; then
    echo -e "${YELLOW}⚠️ yt-dlp 未安装，正在安装...${NC}"
    pip install -U "yt-dlp[default]" --pre
fi

# 检查 Node.js
if ! command -v node &> /dev/null; then
    echo -e "${RED}❌ Node.js 未安装，请先安装 Node.js${NC}"
    echo "下载地址: https://nodejs.org/"
    exit 1
fi

# 检查 ffmpeg（可选）
if ! command -v ffmpeg &> /dev/null; then
    echo -e "${YELLOW}⚠️ ffmpeg 未安装，视频可能无法修复${NC}"
    echo "建议安装: conda install -y ffmpeg -c conda-forge"
fi

# 构建下载命令
echo -e "${GREEN}📥 开始下载...${NC}"
CMD="yt-dlp --js-runtimes node"

# 添加 cookies 参数
if [ -n "$COOKIES_FILE" ] && [ -f "$COOKIES_FILE" ]; then
    CMD="$CMD --cookies \"$COOKIES_FILE\""
    echo "使用 cookies: $COOKIES_FILE"
elif [ -f "$TARGET_DIR/www.youtube.com_cookies.txt" ]; then
    CMD="$CMD --cookies \"$TARGET_DIR/www.youtube.com_cookies.txt\""
    echo "使用 cookies: $TARGET_DIR/www.youtube.com_cookies.txt"
elif [ -f "$TARGET_DIR/cookies.txt" ]; then
    CMD="$CMD --cookies \"$TARGET_DIR/cookies.txt\""
    echo "使用 cookies: $TARGET_DIR/cookies.txt"
else
    echo -e "${YELLOW}⚠️ 未找到 cookies 文件，尝试从浏览器提取...${NC}"
    CMD="$CMD --cookies-from-browser chrome"
fi

# 添加输出格式和路径
CMD="$CMD --merge-output-format mp4"
CMD="$CMD -o \"$TARGET_DIR/%(title)s.%(ext)s\""
CMD="$CMD \"$VIDEO_URL\""

# 执行下载
echo -e "${YELLOW}执行命令: $CMD${NC}"
eval $CMD

# 检查结果
if [ $? -eq 0 ]; then
    echo ""
    echo -e "${GREEN}✅ 下载完成！${NC}"
    echo "================================"
    ls -lh "$TARGET_DIR"/*.mp4 2>/dev/null | tail -5
else
    echo -e "${RED}❌ 下载失败${NC}"
    exit 1
fi
