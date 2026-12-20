# Lab 4: virtual reality with Google Cardboard

Intelligent Interfaces, Universidad de La Laguna, 2026–2027.

A virtual reality scene for Android built with the **Google Cardboard XR Plugin for Unity**: the player walks by looking down or pressing the trigger, and collects objects by looking at them.

## Layout

- `src/`: C# scripts of the custom scene. The scene itself is not included: the saved project only holds the default one.
- `docs/figures/`: screenshots of the Google sample and a GIF of the custom scene.

## SDK and APK

### Software Development Kit (SDK)

A Software Development Kit (SDK) is a set of tools, libraries, and documentation provided to build applications for a specific platform. In virtual reality, the Google Cardboard XR Plugin for Unity serves as an SDK by linking the application with a smartphone's gyroscope and accelerometer.

[Quickstart for Google Cardboard for Unity](https://developers.google.com/cardboard/develop/unity/quickstart)

### Android Package (APK)

An Android Package (APK) is the standard file format for distributing, installing, and running applications on the Android operating system. It functions as an archive containing compiled code binaries, native libraries, scene geometry, textures, audio, and metadata.

## Application Build Process and Versioning Strategy

### Google Cardboard Integration and Initial Sample Build

The development process began by integrating the official Google Cardboard XR Plugin into Unity using the Package Manager. Following the standard integration guidelines provided in the official Google documentation, project settings were modified to target the Android platform. To verify platform compatibility and deployment pipelines, an initial baseline Android Package (APK) was generated using the default Google Cardboard sample scene.

![Google Cardboard sample scene](docs/figures/cardboard-sample-1.png)
![Google Cardboard sample scene](docs/figures/cardboard-sample-2.png)

### Custom Project Build according to Academic Requirements

Following the compilation and execution of the sample application, a second, fully customized APK was generated. This final build incorporated the custom environment, terrain assets, interactive elements, and custom C# scripts designed strictly in accordance with the specifications.

## Scripts

### System Requirements

The specifications required creating an interactive mobile VR scene with look-directed navigation, trigger inputs, individual collectable focus interactions, and global item collection. The behavior was modularized into three C# scripts: `CollectableItem.cs`, `CollectableRetriever.cs`, and `PlayerGazeMovement.cs`.

### CollectableItem.cs

`CollectableItem.cs` manages individual item lifecycles and look interactions by implementing `IPointerEnterHandler` and `IPointerExitHandler`. When the reticle aligns with an item, `OnPointerEnter` starts a coroutine that moves the object toward the player via `Vector3.MoveTowards`. If the user breaks look, `OnPointerExit` halts the coroutine to stop movement immediately. The script also exposes `AttractTowards` for external global attraction calls.

### CollectableRetriever.cs

`CollectableRetriever.cs` acts as a global trigger using `IPointerEnterHandler`. Upon pointer alignment, it queries active entities using `GameObject.FindGameObjectsWithTag("Collectable")`, loops through the array to retrieve each `CollectableItem` component, and invokes `AttractTowards` with the current camera position to attract all items simultaneously.

### PlayerGazeMovement.cs

`PlayerGazeMovement.cs` handles player locomotion. Its `Update` method evaluates three conditions to set a `shouldMove` boolean: downward head tilt past a pitch threshold, touch/pointer presses via Unity's Input System, or Google Cardboard trigger presses. When active, it extracts the camera's forward vector, zeroes the Y component to keep movement grounded, normalizes the vector, and translates the player over time.

### System testing

The implementation and runtime behaviors were tested and verified. A gif demonstration accompanies this report to record the execution and interactions within the scene:

![Custom scene](docs/figures/demo.gif)

## Other information

This code was developed by:

- [Cristhian Adoney Cruz Delgado](https://github.com/CristhianCruzDelgado)

_5 November 2026_
