#!/usr/bin/env bash
# 一键提交并推送
#   用法：./commit.sh                 自动生成提交信息
#         ./commit.sh "fix: 修正电流环 KI"   使用指定信息
#         ./commit.sh -m "..."        同上
set -uo pipefail
cd "$(dirname "$0")" || exit 1

BOLD=$'\033[1m'; DIM=$'\033[2m'; RED=$'\033[31m'
GREEN=$'\033[32m'; YELLOW=$'\033[33m'; RESET=$'\033[0m'

say()  { printf '%s\n' "$*"; }
ok()   { printf '%s✔ %s%s\n' "$GREEN" "$*" "$RESET"; }
warn() { printf '%s! %s%s\n' "$YELLOW" "$*" "$RESET"; }
die()  { printf '%s✘ %s%s\n' "$RED" "$*" "$RESET"; exit 1; }

# ---------- 参数 ----------
msg=""
if [ "${1:-}" = "-m" ]; then shift; msg="${1:-}"; elif [ $# -gt 0 ]; then msg="$*"; fi

# ---------- 环境检查 ----------
git rev-parse --git-dir >/dev/null 2>&1 || die "当前目录不是 git 仓库"
branch="$(git rev-parse --abbrev-ref HEAD)"
[ "$branch" = "HEAD" ] && die "处于游离 HEAD 状态，先切回分支再提交"

# ---------- 提交 ----------
git add -A
committed=0
if git diff --cached --quiet; then
  warn "没有检测到改动，跳过提交"
else
  say "${BOLD}将要提交的改动：${RESET}"
  git --no-pager diff --cached --stat | sed 's/^/  /'
  echo
  if [ -z "$msg" ]; then
    printf '%s提交信息（回车则自动生成）：%s\n> ' "$BOLD" "$RESET"
    IFS= read -r msg || true
  fi
  [ -z "$msg" ] && msg="chore: 更新于 $(date '+%Y-%m-%d %H:%M')"
  git commit -q -m "$msg" || die "提交失败"
  ok "已提交：$msg"
  committed=1
fi

# ---------- 推送 ----------
upstream="$(git rev-parse --abbrev-ref --symbolic-full-name '@{upstream}' 2>/dev/null || true)"
errfile="$(mktemp 2>/dev/null || echo /tmp/foc_push.$$)"

if [ -z "$upstream" ]; then
  say "首次推送，建立上游追踪…"
  git push -u origin "$branch" || { cat "$errfile" 2>/dev/null; die "推送失败"; }
else
  ahead="$(git rev-list --count "@{upstream}..HEAD" 2>/dev/null || echo 0)"
  if [ "$ahead" -eq 0 ] && [ "$committed" -eq 0 ]; then
    ok "本地与远程一致，无需推送"
    rm -f "$errfile"; exit 0
  fi
  if ! git push 2>"$errfile"; then
    if grep -qiE 'rejected|non-fast-forward|fetch first' "$errfile" 2>/dev/null; then
      warn "远程有你的新提交，先用 rebase 合并再推送"
      if ! git pull --rebase --autostash; then
        cat "$errfile"; rm -f "$errfile"; die "rebase 出现冲突，请手动处理后重跑"
      fi
      git push 2>>"$errfile" || { cat "$errfile"; rm -f "$errfile"; die "推送失败"; }
    else
      cat "$errfile"; rm -f "$errfile"; die "推送失败（检查网络或 GitHub 授权）"
    fi
  fi
fi

rm -f "$errfile"
ok "已推送到 origin/$branch"
say "${DIM}最近 3 次提交：${RESET}"
git --no-pager log --oneline -3 | sed 's/^/  /'
