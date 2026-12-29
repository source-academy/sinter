import { defineConfig } from "vite";

export default defineConfig({
  // The demo is served from a subdirectory of GitHub Pages.
  base: "./",
  oxc: { jsx: { runtime: "automatic", importSource: "preact" } },
  resolve: {
    // react-ace is written for React.
    alias: { react: "preact/compat", "react-dom": "preact/compat" },
  },
  build: { outDir: "build" },
});
