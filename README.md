# Guards vs Intruder

Guards vs Intruder

Guards vs Intruder is a stealth gameplay prototype built in Unreal Engine 5.5, where the player infiltrates a secured facility while avoiding coordinated guard AI.

The project focuses on systemic AI behavior, combining multi-agent coordination with a dynamic AI Director that manages global gameplay pressure and adapts the encounter to the player's actions.

Playable Demo: https://drive.google.com/file/d/1o9liQ0RfBblkDs7wk_wuqBdzWv4n94bZ/view

---

## Core Features

### Guard AI System
- Two NPC classes: regular guards and elite units
- Guards patrol the facility and monitor the environment
- Elite units coordinate responses, reinforce key areas, and intercept predicted player movement
- Awareness and alert system for threat escalation and inter-agent communication
- Custom cone-based perception system (narrow, wide, and rear detection angles) implemented using 3D vector math
- Event-driven multi-agent communication system for threat propagation
- Data-driven AI parameters for tuning behavior

---

### AI Director System
- Global tension system driving gameplay pacing
- Controls guard behavior based on player activity and global threat level
- At low tension, guards are assigned to patrol routes closer to the player
- At high tension, nearby guards are reassigned to more distant patrol routes

---

### Behavior Model
- State-based AI architecture:
  - Patrol
  - Chase
  - Hunt
- State transitions driven by:
  - AI Perception events
  - inter-agent communication
  - AI Director directives

---

## Player Interaction Model
- The player can hide inside cabinets
- The player can generate noise to attract guards to specific locations

---

## Design Goal
To build a stealth AI system where guard behavior is driven by a global tension model and multi-agent coordination, creating dynamic and non-scripted responses to player actions.

---

## Tech Stack

- Unreal Engine AI Framework
- Behavior Trees
- AI Perception System
- Event-driven multi-agent architecture
- AI Director global state system
- Custom perception logic using vector-based cone detection

---

## Status

Prototype (in development)
