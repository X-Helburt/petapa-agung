# Petapa Agung project instructions

## Project identity
- This is a Godot 4 project using Projekt J.E.N.O.V.A for C++ scripting. Preserve the project's pinned Godot, Jenova, compiler, SDK, and MSBuild setup.
- Before changing native code or build configuration, inspect the existing Jenova workflow and the project-local `jenova-godot` skill.

## Skill use
- Automatically select and read the installed skills relevant to each request in this project; do not wait for the user to name them.
- For C++/Jenova, runtime, or native build work, use `jenova-godot` together with the relevant Godot skills.
- For Godot gameplay implementation, use `godot-gamedev`; for runtime/editor errors, use `godot-debugging`; for GDScript, use `godot-gdscript`; for scenes/nodes, use `scene-organization` and/or `godot-nodes-scenes`; for tests, use `godot-testing` and/or `godot-gdscript-headless-testing`; for performance work, use `performance-optimization`.
- Add other installed game-development skills only when the requested feature needs them. Avoid installing duplicate skills.
- If a skill or MCP is unavailable in the current chat, say so and continue with the best available project tools; do not claim it was used.

## Godot and Jenova workflow
- The `godot` MCP server is configured for this project. Call `project_info` first; use MCP for project/script checks, game launch/output, runtime input/screenshots, and live scene inspection/editing when its tools are available.
- Prefer editor-connected `scene_*`/`node_*` tools for scene changes so edits are undoable. Do not save a temporary probe; revert test edits before finishing.
- Check `project.godot`, Jenova files, compiler/build definitions, and the existing build launcher before building or running.
- Use the project's configured Godot executable and Jenova build path. Do not substitute versions or compiler/build systems.
- Distinguish Godot project import/editor launch from building Jenova C++ modules; launching Godot does not prove native modules were built.
- Capture actual command output, exit status, and runtime evidence before reporting success. Use headless mode only for features it can exercise; report GUI/screenshot limitations plainly.
- Do not stop existing processes, delete build outputs, alter global Codex configuration, run elevated commands, upload project source, commit, or push unless explicitly requested.
- Preserve unrelated working-tree changes. Review diffs before editing shared files, and make focused changes.
