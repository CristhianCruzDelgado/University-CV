# Lab 7: augmented reality with AR Foundation and Google ARCore

Intelligent Interfaces, Universidad de La Laguna, 2026–2027.

A game for Android built with AR Foundation and the **Google ARCore XR Plugin**. It starts from the car game of the official **Google AR Foundation codelab** and adds a score: packages add a point and spiders subtract one.

## Layout

- `src/`: Unity project. `src/Assets/Starter Package/` holds the starter package of Google (Apache License 2.0) with the changes of the lab in `Spawner.cs`, `CarBehaviour.cs` and `CarManager.cs`.
- `docs/figures/`: screenshots.

## Open the project

Open `src/` with Unity 6000.5.11f1. Unity downloads the packages of `Packages/manifest.json`.

Import the TextMesh Pro essentials when Unity asks for them.

Third-party packs are not included. Import them from the Asset Store to see the scene complete, since the references to their models stay in it: the spider pack with the Black Widow model.

## Objective

The practice requires adapting the Codelab car game so that the car interacts with two different types of objects placed on the detected plane:

- When the car touches a **package**, the score **increases by 1** and a new package appears.
- When the car touches a **spider**, the score **decreases by 1** and a new spider appears.
- The current score is **displayed on screen** at all times.

The specific goals are:

- Set up a Unity project with AR Foundation and the ARCore XR Plugin targeting Android.
- Reproduce the Codelab base game: plane detection, plane locking, reticle and car that follows the reticle.
- Configure the spider in the same way as the package: a prefab with a collider in trigger mode and a spawner that places it randomly on the locked plane.
- Implement the new elements: the `Spider` tag and the scoring mechanic.

**Prerequisites**

- An ARCore-compatible Android device.
- Unity with Android Build Support installed.
- AR Foundation and ARCore XR Plugin packages added through the Package Manager.

## System Architecture and Component Configuration

### Scene Hierarchy Overview

The scene follows the structure proposed by the Codelab, adding a second spawner dedicated to the spiders and a `Canvas` for the score UI.

![Scene hierarchy](docs/figures/scene-hierarchy.png)

*Figure 1: Final Scene Hierarchy showing AR Session, XR Origin, Driving Surface Manager, Reticle Prefab, Package Spawner, Spider Spawner, Car Spawner, Canvas and EventSystem.*

- **AR Session:** controls the lifecycle of the AR experience.
- **XR Origin:** contains the AR camera and the `ARPlaneManager` and `ARRaycastManager` components used for plane detection and raycasting.
- **Driving Surface Manager:** locks the plane selected by the user, which becomes the driving surface.
- **Reticle Prefab:** marks the point of the locked plane the user is aiming at; the car drives towards it.
- **Package Spawner / Spider Spawner:** place a package or a spider at a random position of the locked plane.
- **Car Spawner:** instantiates the car once the plane is locked.
- **Canvas:** holds the TextMeshPro element that shows the score.

### Car Spawner

The `Car Manager` component instantiates the `Car Prefab` and links it with the reticle, the driving surface manager and the text of the score.

![Car Manager component](docs/figures/car-spawner-inspector.png)

*Figure 2: Inspector configuration of the `Car Manager` component.*

### Spider Spawner

The spider is configured exactly like the package. The `Black Widow Variant` prefab includes a collider with **Is Trigger** enabled and the `Spider` tag (the package prefab uses the `Package` tag). The `Spider Spawner` reuses the same `Spawner` script as the packages, changing only the prefab to instantiate.

![Spawner component of the spiders](docs/figures/spider-spawner-inspector.png)

*Figure 3: Inspector configuration of the `Spawner` component used for the spiders, with the `Black Widow Variant` prefab assigned.*

## Scripts

### System Requirements

The specifications required that both packages and spiders reappear after being collected, and that the car keeps track of a score shown on screen. The behavior is distributed between two C# scripts: `Spawner.cs` and `CarBehaviour.cs`.

### Spawner.cs

`Spawner.cs` is a generic version of the Codelab `PackageSpawner`, so it can be reused for any prefab. In `Update`, it reads the `LockedPlane` from the `DrivingSurfaceManager`; if there is a locked plane and no spawned object, it calls `Spawn`, which instantiates the prefab at a random point of the plane. That point is obtained in `FindRandomLocation` by picking a random triangle of the plane mesh and a random point inside it with `RandomInTriangle`. Each frame, the Y coordinate of the spawned object is adjusted to the plane height. Since the spawner checks `SpawnedObject == null`, destroying the object is enough to make a new one appear.

### CarBehaviour.cs

`CarBehaviour.cs` moves the car towards the reticle using `Quaternion.Lerp` for rotation and `Vector3.MoveTowards` for translation. The scoring mechanic is implemented in `OnTriggerEnter`:

- If the other collider has the `Package` tag, the score is increased by 1.
- If the other collider has the `Spider` tag, the score is decreased by 1.

In both cases the touched object is destroyed, so its spawner creates a new one in the next frame, and `UpdateScoreUI` refreshes the text with the current value (`"Score: <score>"`).

## System Testing

The application was built as an Android APK and tested on an ARCore-compatible mobile device. The following behaviors were checked then. The link between the car and the score text, and the trigger of the spider, were corrected in the code afterwards, so the last two need another test on the device:

- [x] Planes are detected and one can be locked as the driving surface.
- [x] The car is spawned on the locked plane and follows the reticle.
- [x] A package and a spider appear at random positions of the locked plane.
- [x] Touching a package adds 1 point and a new package appears.
- [ ] Touching a spider subtracts 1 point and a new spider appears.
- [ ] The score is updated on screen after each collision.

## Other information

This code was developed by:

- [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

_25 November 2026_
