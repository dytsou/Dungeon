#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

PROJECT="${PAGES_PROJECT:-dungeon}"
BRANCH="${PAGES_BRANCH:-main}"
WRANGLER="wrangler@4.173.1"

if ! command -v em++ >/dev/null 2>&1; then
  case "$(uname -s)" in
    Darwin)
      echo "em++ not found. Install Emscripten: brew install emscripten" >&2
      ;;
    Linux)
      echo "em++ not found. Install emsdk:" >&2
      echo "  git clone https://github.com/emscripten-core/emsdk.git ~/emsdk" >&2
      echo "  cd ~/emsdk && ./emsdk install latest && ./emsdk activate latest" >&2
      echo "  source ~/emsdk/emsdk_env.sh" >&2
      ;;
    MINGW*|MSYS*|CYGWIN*)
      echo "em++ not found. Install emsdk (run in PowerShell or cmd, then open a new shell):" >&2
      echo "  git clone https://github.com/emscripten-core/emsdk.git %USERPROFILE%\\emsdk" >&2
      echo "  cd %USERPROFILE%\\emsdk && emsdk install latest && emsdk activate latest" >&2
      echo "  emsdk_env.bat" >&2
      ;;
    *)
      echo "em++ not found. Install Emscripten: https://emscripten.org/docs/getting_started/downloads.html" >&2
      ;;
  esac
  exit 1
fi

make web

commit_hash="$(git rev-parse HEAD)"
commit_message="$(git log -1 --pretty=%s)"
dirty=false
if [ -n "$(git status --porcelain)" ]; then
  dirty=true
fi

WRANGLER_HIDE_BANNER=true npx --yes "$WRANGLER" pages deploy build/web \
  --project-name="$PROJECT" \
  --branch="$BRANCH" \
  --commit-hash="$commit_hash" \
  --commit-message="$commit_message" \
  --commit-dirty="$dirty"
