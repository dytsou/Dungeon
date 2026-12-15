(() => {
  const SAVE_KEY = "dungeon-save-v1";
  const MODIFIER_KEYS = new Set(["Shift", "Control", "Alt", "Meta", "CapsLock", "Dead"]);

  const screen = document.getElementById("screen");
  const out = document.getElementById("out");
  const typed = document.getElementById("typed");
  const caret = document.getElementById("caret");
  const sink = document.getElementById("sink");
  const restartButton = document.getElementById("restart");

  // { mode: "line" | "key", resolve } while the game waits for input, otherwise null.
  let pending = null;

  function scrollToEnd() {
    screen.scrollTop = screen.scrollHeight;
  }

  function append(text) {
    out.append(text);
    scrollToEnd();
  }

  function waitFor(mode, resolve) {
    pending = { mode, resolve };
    sink.value = "";
    typed.textContent = "";
    caret.hidden = false;
    sink.focus();
  }

  function finish(value) {
    const { resolve } = pending;
    pending = null;
    caret.hidden = true;
    typed.textContent = "";
    resolve(value);
  }

  sink.addEventListener("input", () => {
    typed.textContent = sink.value;
    scrollToEnd();
  });

  sink.addEventListener("keydown", (event) => {
    if (!pending || event.isComposing || event.keyCode === 229) return;
    if (pending.mode === "key") {
      if (MODIFIER_KEYS.has(event.key)) return;
      event.preventDefault();
      finish(event.key);
      return;
    }
    if (event.key === "Enter") {
      event.preventDefault();
      const text = sink.value.replace(/\n/g, "");
      sink.value = "";
      append(text + "\n");
      finish(text);
    }
  });

  document.addEventListener("click", (event) => {
    if (pending && !restartButton.contains(event.target)) sink.focus();
  });

  restartButton.addEventListener("click", () => {
    try {
      localStorage.removeItem(SAVE_KEY);
    } catch (_) {}
    location.reload();
  });

  const Module = {
    onOutput: append,
    onClear() {
      out.textContent = "";
    },
    readLine: () => new Promise((resolve) => waitFor("line", resolve)),
    readKey: () => new Promise((resolve) => waitFor("key", resolve)),
    saveGame(text) {
      try {
        localStorage.setItem(SAVE_KEY, text);
      } catch (_) {}
    },
    loadGame() {
      try {
        return localStorage.getItem(SAVE_KEY);
      } catch (_) {
        return null;
      }
    },
    clearGame() {
      try {
        localStorage.removeItem(SAVE_KEY);
      } catch (_) {}
    },
  };

  createDungeonModule(Module).catch((error) => {
    append("\n[error] " + error + "\n");
  });
})();
