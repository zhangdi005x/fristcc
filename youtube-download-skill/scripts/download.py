#!/usr/bin/env python3
"""
YouTube Download Script
用法: python download.py <youtube_url> <target_dir> [--cookies cookies_file]
"""

import subprocess
import sys
import os
import argparse
from pathlib import Path


def check_command(cmd):
    """检查命令是否可用"""
    try:
        subprocess.run([cmd, '--version'],
                      capture_output=True,
                      check=True)
        return True
    except (subprocess.CalledProcessError, FileNotFoundError):
        return False


def find_cookies(target_dir):
    """查找 cookies 文件"""
    # 检查目标目录
    for name in ['www.youtube.com_cookies.txt', 'cookies.txt']:
        path = Path(target_dir) / name
        if path.exists():
            return str(path)

    # 检查 Downloads 目录
    downloads = Path.home() / 'Downloads'
    for name in ['www.youtube.com_cookies.txt', 'cookies.txt']:
        path = downloads / name
        if path.exists():
            return str(path)

    return None


def download_video(url, target_dir, cookies_file=None):
    """下载 YouTube 视频"""

    print("🎬 YouTube Download Script")
    print("=" * 40)

    # 创建目标目录
    Path(target_dir).mkdir(parents=True, exist_ok=True)

    # 检查 yt-dlp
    print("📦 检查依赖...")
    if not check_command('yt-dlp'):
        print("⚠️ yt-dlp 未安装，正在安装...")
        subprocess.run([sys.executable, '-m', 'pip', 'install', '-U',
                       'yt-dlp[default]', '--pre'], check=True)

    # 检查 Node.js
    if not check_command('node'):
        print("❌ Node.js 未安装，请先安装 Node.js")
        print("下载地址: https://nodejs.org/")
        sys.exit(1)

    # 检查 ffmpeg（可选）
    if not check_command('ffmpeg'):
        print("⚠️ ffmpeg 未安装，视频可能无法修复")
        print("建议安装: conda install -y ffmpeg -c conda-forge")

    # 构建命令
    cmd = ['yt-dlp', '--js-runtimes', 'node', '--merge-output-format', 'mp4']

    # 处理 cookies
    if cookies_file and os.path.exists(cookies_file):
        cmd.extend(['--cookies', cookies_file])
        print(f"使用 cookies: {cookies_file}")
    else:
        found_cookies = find_cookies(target_dir)
        if found_cookies:
            cmd.extend(['--cookies', found_cookies])
            print(f"使用 cookies: {found_cookies}")
        else:
            print("⚠️ 未找到 cookies 文件，尝试从浏览器提取...")
            cmd.extend(['--cookies-from-browser', 'chrome'])

    # 输出路径
    output_template = os.path.join(target_dir, '%(title)s.%(ext)s')
    cmd.extend(['-o', output_template, url])

    # 执行下载
    print(f"\n📥 开始下载...")
    print("-" * 40)

    result = subprocess.run(cmd)

    if result.returncode == 0:
        print("\n" + "=" * 40)
        print("✅ 下载完成！")
        print("=" * 40)

        # 列出下载的文件
        mp4_files = list(Path(target_dir).glob('*.mp4'))
        for f in mp4_files[-5:]:  # 显示最近5个
            size = f.stat().st_size / (1024 * 1024)  # MB
            print(f"  📁 {f.name} ({size:.1f} MB)")
    else:
        print("\n❌ 下载失败")
        sys.exit(1)


def main():
    parser = argparse.ArgumentParser(
        description='YouTube 视频下载工具',
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
示例:
  python download.py https://www.youtube.com/shorts/xxx ./videos
  python download.py https://youtu.be/xxx ./videos --cookies cookies.txt
        """
    )

    parser.add_argument('url', help='YouTube 视频链接')
    parser.add_argument('target_dir', help='目标文件夹路径')
    parser.add_argument('--cookies', help='Cookies 文件路径')

    args = parser.parse_args()

    download_video(args.url, args.target_dir, args.cookies)


if __name__ == '__main__':
    main()
