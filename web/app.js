(() => {
  const SAVE_KEY = "dungeon-save-v1";
  const MODIFIER_KEYS = new Set(["Shift", "Control", "Alt", "Meta", "CapsLock"]);

  const screen = document.getElementById("screen");
  const form = document.getElementById("form");
  const input = document.getElementById("input");
  const restartButton = document.getElementById("restart");

  let pending = null;

  function append(text) {
    screen.append(document.createTextNode(text));
    screen.scrollTop = screen.scrollHeight;
  }

  function waitFor(mode, resolve) {
    pending = { mode, resolve };
    input.disabled = mode === "key";
    input.placeholder = mode === "key" ? "Press any key..." : "";
    if (mode === "line") input.focus();
  }

  form.addEventListener("submit", (event) => {
    event.preventDefault();
    if (!pending || pending.mode !== "line") return;
    const text = input.value;
    input.value = "";
    input.disabled = true;
    append(text + "\n");
    const { resolve } = pending;
    pending = null;
    resolve(text);
  });

  window.addEventListener("keydown", (event) => {
    if (!pending || pending.mode !== "key" || MODIFIER_KEYS.has(event.key)) return;
    event.preventDefault();
    const { resolve } = pending;
    pending = null;
    resolve(event.key);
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
      screen.textContent = "";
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
