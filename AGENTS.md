# Instructions for AI agents

## Commands

Sinter is a C11 library built with CMake.

* Build and test: `mkdir build && cd build && cmake .. -DCMAKE_BUILD_TYPE=Release && make -j4 && make test` (CTest runs the programs in `test_programs` on the runner and compares the output). CI also builds with `-DCMAKE_BUILD_TYPE=Debug -DSINTER_DEBUG_LOGLEVEL=2 -DSINTER_DEBUG_MEMORY_CHECK=1`, with clang, and with `-DSINTER_TEST_SHORT_DOUBLE=1`; a change to the VM should pass these too.
* A test is a Source program with its compiled bytecode and its expected output: `test_programs/<name>.js`, `<name>.svm` and `<name>.out`, registered in `vm/test/CMakeLists.txt` (`add_run_test(<name>)`; the output is stdout only). Compile with the reference compiler: `cd tools/compiler && yarn install && node svmc.js ../../test_programs/<name>.js`, then write the `.out` from the runner's output and check it by hand.
* The primitives are in `vm/src/primitives.c`, in the order of the table `sivmfn_primitives`; the compiler gives a primitive its name (for example `get_time`).
* The web demo (`devices/wasm`) needs Emscripten and Node (`.node-version`); CI builds it. Build the WASM module first (`devices/wasm/README.md`), then in `devices/wasm/web`: `yarn lint`, `yarn build` (Vite), `yarn dev`. Keep `public/sw.js` and `public/sw-esm.js`: they remove the service worker that visitors of earlier versions still have.

## Comments

* Write no comment by default. Add one only to say why: a constraint, a non-obvious decision, a workaround, an invariant, or a trap.
* Never say what the code already says. Never tell history: no issue or pull request numbers (a TODO is the exception, below), review findings, "used to" or "previously". That belongs in the commit message and the pull request.
* No commented-out code. Delete it; git remembers.
* A TODO links an issue: `TODO(#123): ...`. This is the one place for an issue number in a comment, because the link is what keeps the TODO from rotting.
* When you change or delete code, fix or delete the comments about it.
* Documentation comments on what `vm/include/sinter.h` and the headers in `vm/include/sinter/` expose.
* Generated, never hand-edited: the `.svm` files (compiled from the `.js` next to them) and `build/`.
* To clean up existing comments, follow the guide <https://docs.sourceacademy.org/developer/comment-cleanup> (source: `app/developer/comment-cleanup.md` in the `docs` repository).
