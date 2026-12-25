#!/usr/bin/env python3
"""Compile and run the music player's end-to-end smoke tests."""

from __future__ import annotations

import os
import re
import shutil
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "music-play" / "music_player.c"
BUILD_DIR = ROOT / "tests" / "_build"
EXE = BUILD_DIR / "music_player_test.exe"
UNIT_TEST_SOURCE = ROOT / "tests" / "unit_tests.c"
UNIT_TEST_EXE = BUILD_DIR / "unit_tests.exe"


def find_gcc() -> str:
    candidates = [
        os.environ.get("CC"),
        shutil.which("gcc"),
        r"D:\soft\Dev-Cpp\MinGW64\bin\gcc.exe",
        r"C:\msys64\mingw64\bin\gcc.exe",
        r"C:\msys64\ucrt64\bin\gcc.exe",
    ]
    for candidate in candidates:
        if candidate and Path(candidate).exists():
            return candidate
    raise SystemExit("未找到 gcc，请把 CC 环境变量设置为 gcc 可执行文件的路径。")


def run_command(command: list[str]) -> subprocess.CompletedProcess[bytes]:
    return subprocess.run(command, capture_output=True, timeout=30)


def compile_program(gcc: str) -> None:
    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    result = run_command(
        [
            gcc,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Wpedantic",
            "-O2",
            "-finput-charset=UTF-8",
            "-fexec-charset=UTF-8",
            str(SOURCE),
            "-o",
            str(EXE),
        ]
    )
    if result.returncode != 0:
        sys.stderr.buffer.write(result.stderr)
        raise SystemExit("编译失败")
    if result.stderr.strip():
        sys.stderr.buffer.write(result.stderr)
        raise SystemExit("编译时出现警告")


def list_block(text: str, header: str) -> list[str]:
    """Return the first column text of each table row below a display header."""
    start = text.index(header)
    body = text[start + len(header):]
    body = body.split("================", 1)[0]
    rows: list[str] = []
    for line in body.splitlines():
        line = line.strip()
        if not line or line.startswith("序号") or line.startswith("-----"):
            continue
        # The first column is the sequence number; the rest starts with the name.
        match = re.match(r"^\d+\s+(.*)$", line)
        if match:
            rest = match.group(1).strip()
            rows.append(rest)
    return rows


def first_column_names(rows: list[str], known_names: list[str]) -> list[str]:
    names: list[str] = []
    for row in rows:
        for name in sorted(known_names, key=len, reverse=True):
            if row.startswith(name):
                names.append(name)
                break
    return names


def main() -> int:
    gcc = find_gcc()
    compile_program(gcc)

    input_lines = [
        # ---------- 歌曲管理：添加四首歌曲 ----------
        "1", "1", "晴天", "周杰伦", "叶惠美",
        "1", "稻香", "周杰伦", "魔杰座",
        "1", "七里香", "周杰伦", "七里香",
        "1", "夜曲", "周杰伦", "十一月的萧邦",
        "5",                                         # 显示所有歌曲
        # ---------- 查找 ----------
        "4", "晴天",
        "4", "不存在",
        # ---------- 排序并验证顺序 ----------
        "6", "5",
        # ---------- 修改歌曲信息 ----------
        "3", "稻香", "稻香 (Live)", "", "",
        "5",
        # ---------- 删除歌曲 ----------
        "2", "七里香",
        "2", "不存在",
        "5",
        "0",                                         # 返回主菜单
        # ---------- 播放队列管理 ----------
        "2",
        "1", "夜曲",
        "1", "晴天",
        "1", "稻香 (Live)",
        "1", "不存在",
        "2",                                         # 显示播放队列
        "4",                                         # 随机打乱
        "2",
        "3",                                         # 清空播放队列
        "2",
        "0",                                         # 返回主菜单
        # ---------- 空队列播放 ----------
        "4",
        # ---------- 加入队列并播放 ----------
        "2", "1", "晴天", "1", "夜曲", "0",
        "4",                                         # 播放晴天
        "4",                                         # 播放夜曲
        "3",                                         # 查看播放历史
        "5",                                         # 从歌曲列表随机播放一首
        "3",                                         # 再次查看播放历史
        # ---------- 无效输入与退出 ----------
        "abc", "99", "0",
    ]

    input_data = ("\n".join(input_lines) + "\n").encode("utf-8")
    result = subprocess.run(
        [str(EXE)], input=input_data, capture_output=True, timeout=20
    )
    stdout = result.stdout.decode("utf-8", errors="strict").replace("\r\n", "\n")
    stderr = result.stderr.decode("utf-8", errors="replace")

    assert result.returncode == 0, f"程序退出码为 {result.returncode}"
    assert stderr == "", f"程序向 stderr 输出了内容：{stderr!r}"

    # 欢迎、退出和无效选择
    assert "欢迎使用音乐播放器！" in stdout
    assert "感谢使用，再见！" in stdout
    assert stdout.count("无效的选择，请重新输入！") == 2

    # 歌曲列表的显示顺序
    song_headers = [m.start() for m in re.finditer("========== 歌曲列表 ==========", stdout)]
    blocks = []
    for i, start in enumerate(song_headers):
        end = song_headers[i + 1] if i + 1 < len(song_headers) else len(stdout)
        blocks.append(stdout[start:end])
    assert len(blocks) == 4, f"应显示 4 次歌曲列表，实际 {len(blocks)} 次"

    all_song_names = ["晴天", "稻香 (Live)", "七里香", "夜曲", "稻香"]
    initial = first_column_names(list_block(blocks[0], blocks[0].splitlines()[0]), all_song_names)
    assert initial == ["晴天", "稻香", "七里香", "夜曲"], initial

    after_sort = first_column_names(list_block(blocks[1], blocks[1].splitlines()[0]), all_song_names)
    assert after_sort == ["七里香", "夜曲", "晴天", "稻香"], after_sort

    after_modify = first_column_names(list_block(blocks[2], blocks[2].splitlines()[0]), all_song_names)
    assert after_modify == ["七里香", "夜曲", "晴天", "稻香 (Live)"], after_modify

    after_delete = first_column_names(list_block(blocks[3], blocks[3].splitlines()[0]), all_song_names)
    assert after_delete == ["夜曲", "晴天", "稻香 (Live)"], after_delete

    # 查找、修改、删除的结果
    assert '未找到歌曲 "不存在"！' in stdout
    assert "找到歌曲：" in stdout
    assert "专辑：叶惠美" in stdout
    assert "歌曲列表已按名称排序！" in stdout
    assert "歌曲信息修改成功！" in stdout
    assert '歌曲 "七里香" 删除成功！' in stdout

    # 播放队列
    queue_headers = [m.start() for m in re.finditer("========== 播放队列 ==========", stdout)]
    queue_blocks = []
    for i, start in enumerate(queue_headers):
        end = queue_headers[i + 1] if i + 1 < len(queue_headers) else stdout.index("========== 播放历史 ==========", start) if "========== 播放历史 ==========" in stdout[start:] else len(stdout)
        queue_blocks.append(stdout[start:end])
    assert len(queue_blocks) == 2, f"应显示 2 次非空播放队列，实际 {len(queue_blocks)} 次"

    known_queue_names = ["晴天", "夜曲", "稻香 (Live)"]
    first_queue = first_column_names(list_block(queue_blocks[0], queue_blocks[0].splitlines()[0]), known_queue_names)
    assert first_queue == ["夜曲", "晴天", "稻香 (Live)"], first_queue
    assert "队列中共有 3 首歌曲" in queue_blocks[0]
    assert "播放队列已随机打乱！" in stdout
    assert "队列中共有 3 首歌曲" in queue_blocks[1]
    shuffled_queue = first_column_names(list_block(queue_blocks[1], queue_blocks[1].splitlines()[0]), known_queue_names)
    assert sorted(shuffled_queue) == sorted(known_queue_names), shuffled_queue
    assert "播放队列已清空！" in stdout
    # 一次来自清空后的“显示播放队列”，一次来自空队列的“播放歌曲”。
    assert stdout.count("播放队列为空！") == 2
    assert '未找到歌曲 "不存在"！请先在歌曲管理中添加该歌曲。' in stdout

    # 播放与播放历史（栈：最近播放的在最前面）
    played = re.findall(r"正在播放：\n  名称：([^\n]+)", stdout)
    assert played == ["晴天", "夜曲"], played
    history_headers = [m.start() for m in re.finditer("========== 播放历史 ==========", stdout)]
    assert len(history_headers) == 2, len(history_headers)
    first_history = stdout[history_headers[0]:history_headers[1]]
    second_history = stdout[history_headers[1]:]
    first_history_names = first_column_names(
        list_block(first_history, "========== 播放历史 =========="), known_queue_names
    )
    assert first_history_names == ["夜曲", "晴天"], first_history_names
    assert "历史记录中共有 2 首歌曲" in first_history

    random_match = re.search(r"正在随机播放：\n  名称：([^\n]+)", stdout)
    assert random_match is not None, "没有出现随机播放结果"
    random_name = random_match.group(1)
    assert random_name in known_queue_names, random_name

    second_history_names = first_column_names(
        list_block(second_history, "========== 播放历史 =========="), known_queue_names
    )
    assert second_history_names == [random_name, "夜曲", "晴天"], second_history_names
    assert "历史记录中共有 3 首歌曲" in second_history

    # 空队列播放尝试不会把空歌曲压入播放历史
    assert stdout.index("播放队列为空！") < stdout.index("正在播放：\n  名称：晴天")

    # 运行独立的单元测试（队列、栈、链表的边界行为）
    unit = run_command(
        [
            gcc,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Wpedantic",
            "-O2",
            "-finput-charset=UTF-8",
            "-fexec-charset=UTF-8",
            str(UNIT_TEST_SOURCE),
            "-o",
            str(UNIT_TEST_EXE),
        ]
    )
    if unit.returncode != 0:
        sys.stderr.buffer.write(unit.stderr)
        raise SystemExit("单元测试编译失败")
    unit_run = run_command([str(UNIT_TEST_EXE)])
    if unit_run.returncode != 0:
        sys.stderr.buffer.write(unit_run.stdout)
        sys.stderr.buffer.write(unit_run.stderr)
        raise SystemExit("单元测试运行失败")
    assert b"All unit tests passed." in unit_run.stdout

    print("PASS: smoke tests (菜单/链表/队列/栈/随机播放)")
    print("PASS: unit tests (链表/队列/栈边界行为)")
    print("All tests passed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
