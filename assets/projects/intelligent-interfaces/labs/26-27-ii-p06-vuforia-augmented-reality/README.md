# Lab 6: augmented reality with Vuforia

Intelligent Interfaces, Universidad de La Laguna, 2026–2027.

An augmented reality application with the Vuforia Engine: the camera detects two image targets and a different 3D model is rendered over each of them.

## Layout

- `src/`: Unity project. The scene is `src/Assets/VuforiaScene.unity`.
- `docs/figures/`: the target database and a GIF of the result.

## Open the project

Open `src/` with Unity 6000.5.11f1. Unity downloads the packages of `Packages/manifest.json`, except Vuforia Engine 11.4.4: download it from [developer.vuforia.com](https://developer.vuforia.com/) into `src/Packages/`. Then write a license key of your own in the Vuforia configuration.

Third-party packs are not included. Import them from the Asset Store to see the scene complete, since the references to their models stay in it: LowPoly Soldiers Demo.

## Objective

The practice requires demonstrating a working AR application in which **two tracking targets** are registered, each of them associated with a **different 3D object**. When the tracking algorithm detects a target in the camera feed, the corresponding 3D model is rendered anchored to it. When the target is lost, the model is hidden.

The specific goals are:

- Integrate the Vuforia Engine into a Unity3D project.
- Replace the default camera with the Vuforia `ARCamera` and configure the application license.
- Create and import a target database from the Vuforia Target Manager.
- Configure two `Image Target` objects and attach a distinct 3D model to each.
- Validate the behavior at runtime using a webcam and the target images displayed on a mobile device.

**Prerequisites**

- A free Vuforia developer account at [developer.vuforia.com](https://developer.vuforia.com/).
- A generated **License Key**.
- Vuforia Engine support enabled in the Unity installation or imported as a package.

## Project Setup

### 1. Project creation and Vuforia integration

1. A new Unity project was created.
2. The Vuforia Engine was added to the project.
3. The default `Main Camera` was **deleted** and replaced by the Vuforia `ARCamera` prefab.

### 2. License Key

A license key for the application was generated in the Vuforia web and pasted into the **License Key** field of the `Vuforia Behaviour` component attached to the `ARCamera`.

> **Security note:** the license key is a credential. It is **not** published in
> this repository and must be supplied locally in the Inspector before running
> the project.

### 3. Target database

The tracking targets were created in the Vuforia [Target Manager](https://developer.vuforia.com/targetmanager):

1. A new **Device Database** was created.
2. Two images were uploaded as `Single Image` targets with their real width defined.
3. The augmentability rating of each target was reviewed in order to guarantee stable tracking.
4. The database was downloaded as a Unity package (`.unitypackage`) and imported into the project.

![Target Manager](docs/figures/target-manager.png)

*Figure 1: Target Manager showing the database with the two registered image targets.*

## System Architecture and Component Configuration

### Scene Hierarchy Overview

The scene is organized around the Vuforia camera and one `ImageTarget` per tracked image. Each 3D object is a **child** of its target, so that it inherits the target's position, rotation and scale as tracked by the algorithm.

```text
Scene
├── ARCamera                (Vuforia Behaviour, Database Load Behaviour)
├── Directional Light
├── ImageTarget1            (Image Target Behaviour)
│   └── Soldier1            (3D Asset Store object)
├── ImageTarget2            (Image Target Behaviour)
│   └── Soldier2            (3D Asset Store object)
└── Plane
```

### ARCamera

- Replaces the default `Main Camera`.
- `Vuforia Behaviour` holds the license key.
- `Database Load Behaviour` loads and activates the target database.

### Image Targets

Each `ImageTarget` instance contains an `Image Target Behaviour` component configured as follows:

- **Type:** Predefined (from the imported database).
- **Database:** `Unity-p06`.
- **Image Target:** the specific target of the database assigned to that instance.

## System Testing

The application was tested in Play Mode using a webcam. The two target images were displayed on a mobile phone screen and shown to the camera. The following behaviors were verified:

- [x] Target 1 is detected and its 3D object is rendered over it.
- [x] Target 2 is detected and its 3D object is rendered over it.
- [x] Each target renders **only its own** object.
- [x] The objects follow the target when it is moved or rotated.
- [x] The objects disappear when the target leaves the camera view.

Only one target is tracked at a time, since `maxSimultaneousImageTargets` is 1 in the Vuforia configuration.

## Demo

![Demo](docs/figures/demo.gif)

## Other information

This code was developed by:

- [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

_13 November 2026_
