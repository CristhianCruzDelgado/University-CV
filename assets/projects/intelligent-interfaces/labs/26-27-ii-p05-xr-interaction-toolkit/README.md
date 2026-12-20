# Lab 5: XR Interaction Toolkit

Intelligent Interfaces, Universidad de La Laguna, 2026–2027.

A virtual reality scene with the Universal Render Pipeline, OpenXR and the XR Interaction Toolkit: an `XR Origin` with locomotion, ray and direct interactors, and three objects that can be grabbed.

## Layout

- `src/`: Unity project. The scripts are in `src/Assets/`.
- `docs/figures/`: screenshots.

## Open the project

Open `src/` with Unity 6000.5.11f1. Unity downloads the packages of `Packages/manifest.json`.

Import the TextMesh Pro essentials when Unity asks for them.

Third-party packs are not included. Import them from the Asset Store to see the scene complete, since the references to their models stay in it: LowPoly Soldiers Demo.

## System Architecture and Component Configuration

### Scene Hierarchy Overview

The scene architecture separates the spatial rig, interaction managers, environment, and user interface.

![Scene hierarchy](docs/figures/scene-hierarchy.png)

*Figure 1: Final Scene Hierarchy showing Plane, Cube, Sphere, Soldier from the Asset Store, UI Canvas, Event system, XR Interaction Manager and XR Origin*

### XR Origin & Locomotion Setup

The generic camera was replaced by the `XR Origin (VR)` prefab. To support navigation and orientation, two core locomotion components were attached directly to the `XR Origin` GameObject:
- **Locomotion Mediator:** Acts as the central registry coordinating movement requests across providers.
- **Teleportation Provider:** Handles ray-based locomotion for instantaneous spatial transition.

### Interactable Entities Setup

1. **Ray Interactables (Cube & Sphere):**
   - Configured with `Rigidbody` and Colliders.
   - Attached to custom script `ColorChangeOnSelect.cs`, listening to `selectEntered` events triggered by the `XR Ray Interactor`.

2. **Direct Interactable (Asset Store Object):**
   - Configured with a `Rigidbody` and Colliders.
   - Attached to `UIUpdateOnGrab.cs` to trigger text updates on selection.

![Inspector of the Asset Store object](docs/figures/grabbable-object-inspector.png)

*Figure 2: Inspector configuration of the Asset Store object featuring Colliders, Rigidbody, XR Grab Interactable, and UIUpdateOnGrab components.*

## Scripts

### System Requirements

The specifications required creating an interactive VR scene supporting both Ray and Direct Interactors, object state modification on selection, and dynamic UI updates upon interaction. The behavior was modularized into two C# scripts: `ColorChangeOnSelect.cs` and `UIUpdateOnGrab.cs`.

### ColorChangeOnSelect.cs

`ColorChangeOnSelect.cs` manages dynamic material color changes on Ray Interactor targeting. In `Awake`, it caches references to its `XRGrabInteractable` and `Renderer` components. Upon event registration in `OnEnable`, it listens to `selectEntered` and `selectExited`. When selected by a ray, `OnSelectEnter` changes the material color to green; upon release, `OnSelectExit` restores the original cached material color.

### UIUpdateOnGrab.cs

`UIUpdateOnGrab.cs` connects physical object manipulation with user interface updates. When the Direct Interactor grabs the Asset Store object, `OnGrab` modifies the TextMeshPro text inside the Canvas, found by its `Text` tag, to show `"Asset Store Object: Grabbed!"`. When released, `OnRelease` updates the status to `"Asset Store Object: Released"`.

## System testing

The implementation and runtime behaviors were tested and verified in Play Mode using the XR Interaction Simulator. A demonstration accompanies this report to record controller movement, ray selection, and UI updates within the scene:

![Play mode](docs/figures/play-mode.png)

Figure 3: Play Mode view demonstrating active controllers, ray interactors, and simulated VR hands projecting toward target objects.

## Other information

This code was developed by:

- [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

_5 November 2026_
