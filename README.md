# AIDirector_Guard_Intruder

AIDirector_Guard_Intruder is a stealth gameplay prototype where the player infiltrates a secured facility and reaches a final objective while avoiding coordinated guard AI.

The project focuses on systemic AI behavior, combining multi-agent coordination with a dynamic AI Director that controls global gameplay pressure.

---

## Core Features

### Guard AI System
- Two enemy archetypes: Patrol and Elite units
- Patrol units handle local navigation and area surveillance
- Elite units coordinate responses, reinforce key areas, and intercept predicted player paths
- Shared awareness system for threat escalation and communication between agents

---

### AI Director System
- Global tension system driving gameplay pacing
- Dynamic adjustment of:
  - Guard density
  - Alertness level
  - Aggression behavior
- Reacts to player actions to shape encounter intensity

---

### Behavior Model
- State-based AI architecture:
  - Patrol
  - Chase
  - Hunt
- Transitions driven by:
  - AI Perception
  - Inter-agent communication
  - AI Director directives
- Focus on systemic, non-scripted emergent behavior

---

## Design Goal

To create a stealth experience where enemy coordination and global pressure adapt dynamically to player behavior, producing emergent gameplay rather than scripted encounters.

---

## Tech Notes
- Unreal Engine AI framework
- Behavior Trees
- AI Perception system
- Multi-agent coordination logic
- AI Director global state system

---

## Status
Prototype (in development / experimental AI systems)
