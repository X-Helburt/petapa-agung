# Graph Report - Petapa agung  (2026-12-12)

## Corpus Check
- cluster-only mode — file stats not available

## Summary
- 45 nodes · 58 edges · 6 communities (4 shown, 2 thin omitted)
- Extraction: 98% EXTRACTED · 2% INFERRED · 0% AMBIGUOUS · INFERRED: 1 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `061d1955`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- atur_hitbox_serang
- tress_healt.cpp
- OrgRuntimeState
- OrgState

## God Nodes (most connected - your core abstractions)
1. `OrgRuntimeState` - 9 edges
2. `OrgState` - 5 edges
3. `atur_hitbox_serang()` - 5 edges
4. `OnPhysicsProcess()` - 5 edges
5. `OnReady()` - 5 edges
6. `mainkan_animasi_idle()` - 4 edges
7. `tentukan_state_org()` - 3 edges
8. `OnAwake()` - 3 edges
9. `OnDestroy()` - 2 edges
10. `OnDestroy()` - 2 edges

## Surprising Connections (you probably didn't know these)
- `OnPhysicsProcess()` --calls--> `tentukan_state_org()`  [INFERRED]
  org.cpp → state org/orgStates.hpp

## Import Cycles
- None detected.

## Communities (6 total, 2 thin omitted)

### Community 0 - "atur_hitbox_serang"
Cohesion: 0.22
Nodes (6): atur_hitbox_serang(), mainkan_animasi_idle(), OnDestroy(), OnPhysicsProcess(), OnReady(), tentukan_state_org()

### Community 2 - "tress_healt.cpp"
Cohesion: 0.27
Nodes (4): OnAwake(), OnDestroy(), OnProcess(), OnReady()

### Community 3 - "OrgRuntimeState"
Cohesion: 0.22
Nodes (9): OrgRuntimeState, ai_state, attack_active_time, attack_cooldown, damage, dead, health, invulnerable (+1 more)

### Community 4 - "OrgState"
Cohesion: 0.50
Nodes (4): OrgState, Attack, Idle, Walk

## Knowledge Gaps
- **11 isolated node(s):** `ai_state`, `attack_active_time`, `attack_cooldown`, `damage`, `dead` (+6 more)
  These have ≤1 connection - possible missing edges. (Counts symbols only; 23 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **2 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `OrgRuntimeState` connect `OrgRuntimeState` to `org.cpp`?**
  _High betweenness centrality (0.326) - this node is a cross-community bridge._
- **What connects `ai_state`, `attack_active_time`, `attack_cooldown` to the rest of the system?**
  _11 weakly-connected nodes found - possible missing edges._
- **Why does `OrgState` connect `OrgState` to `atur_hitbox_serang`, `org.cpp`?**
  _High betweenness centrality (0.130) - this node is a cross-community bridge._
- **Why does `OnReady()` connect `atur_hitbox_serang` to `org.cpp`?**
  _High betweenness centrality (0.058) - this node is a cross-community bridge._