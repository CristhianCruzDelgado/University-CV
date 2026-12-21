# Seminar 5: virtual worlds

Intelligent Interfaces, Universidad de La Laguna, 2026–2027. Made in a group of 3.

Transformations, cameras and matrices in Unity.

- The theory questions (1, 2–3, 4 and 16) are answered with their justification.
- The practical ones were solved in Unity with the scripts of [`src/Assets/Scripts/`](src/Assets/Scripts/). Each exercise names its scene and shows the **values obtained when it ran**, checked against the theory.

The scenes, objects, scripts and buttons were translated into English after the screenshots were taken, so the screenshots show the Spanish names.

### Index

| Ex. | Topic | Scene | Script |
|---|---|---|---|
| 1 | Functions for translation, rotation and scale | — | — |
| 2–3 | Order of the transformations (R·S against S·R) | `Exercises02To03` | — |
| 4 | `TransformPoint`: local point → world | — | — |
| 5–6 | Near clip plane: partial and total clipping | `Exercises05To06` | `Exercise05To06NearClip` |
| 7 | FOV from code and dolly zoom | `Exercise07` | `Exercise07DollyZoom` |
| 8 | Orthographic projection from C# | `Exercise08` | `Exercise08Projection` |
| 9 | Rotations with `Quaternion` | `Exercise09` | `Exercise09Quaternions` |
| 10–13 | Matrices P (perspective and orthographic), M and V | `Exercises10To13` | `Exercise10To13Matrices` |
| 14 | Script that computes the MVP | `Exercise14` | `Exercise14Mvp` |
| 15 | Rotation in `Start` and the resulting local → world matrix | `Exercise15` | `Exercise15RotationOnStart` |
| 16 | Model matrix by hand | — | — |
| 17–19 | Scene with three cubes and pipeline debugger | `Exercises17To19` | `Exercise17To19MatrixDebugger` |

### Layout

- `src/`: Unity project (Unity 6000.6.3f1, URP): one scene per exercise or group of exercises, the scripts with the shared `MatrixFormatter.cs`, and the materials of the cubes.
- `docs/seminar-05-assignment.pdf`: statement, in Spanish.
- `docs/figures/`: screenshots and GIFs.

## 1. Functions and properties for translation, rotation and scale (local and global)

Everything goes through the `Transform` component (`transform` inside a `MonoBehaviour`).

| Operation | Global space (World) | Local space (relative to the parent or to the object) |
|---|---|---|
| **Translation (assign)** | `transform.position = v;` | `transform.localPosition = v;` |
| **Translation (incremental)** | `transform.Translate(v, Space.World);` | `transform.Translate(v);` / `transform.Translate(v, Space.Self);` |
| **Rotation (assign)** | `transform.rotation = q;` / `transform.eulerAngles = e;` | `transform.localRotation = q;` / `transform.localEulerAngles = e;` |
| **Rotation (incremental)** | `transform.Rotate(e, Space.World);` / `transform.Rotate(axis, angle, Space.World);` / `transform.rotation = q * transform.rotation;` | `transform.Rotate(e);` (Space.Self by default) / `transform.rotation = transform.rotation * q;` |
| **Rotation around a point** | `transform.RotateAround(point, axis, angle);` | — |
| **Face a point** | `transform.LookAt(target, Vector3.up);` | — |
| **Scale** | `transform.lossyScale` (**read only**: approximate global scale, includes that of the parents) | `transform.localScale = s;` |

Other useful functions:

- `SetPositionAndRotation(pos, rot)` and `SetLocalPositionAndRotation(pos, rot)` assign both at once, which is more efficient.
- Axes of the object in global coordinates: `transform.right`, `transform.up`, `transform.forward`.
- Conversion between spaces:
  - Points (position, rotation and scale): `TransformPoint` / `InverseTransformPoint`.
  - Directions (rotation only): `TransformDirection` / `InverseTransformDirection`.
  - Vectors (rotation and scale): `TransformVector` / `InverseTransformVector`.
- Matrices: `transform.localToWorldMatrix`, `transform.worldToLocalMatrix`, `Matrix4x4.TRS(t, r, s)`.

> **Note:** Unity does not allow a global scale to be assigned directly. To get a global scale `S`, divide by the scale of the parent: `localScale = S / parent.lossyScale`, component by component.

## 2 and 3. Sequence A (scale, then rotate 45° in Z) against sequence B (rotate 45° in Z, then scale)

### Short answer

**No, in general the result is not the same.** The composition of affine transformations is **not commutative** when rotation and non-uniform scale are mixed: `R·S ≠ S·R`.

### Geometric justification

Take a unit cube and look at its front face, a square:

- **Sequence A (S, then R):** the square is first stretched in X into a 2×1 **rectangle**. Rotated 45° it is still a rectangle, only tilted. The 90° angles are kept.
- **Sequence B (R, then S):** the square is first turned 45° into a **diamond**, with its diagonals on the axes. It is then stretched along the **global** X axis, which no longer matches any side of the square. Its angles stop being 90°, as if there were a **shear**.

### Algebraic justification

With column vectors (the convention of Unity), applying T1 and then T2 is `M = T2 · T1`.

With c = cos 45° = s = sin 45° = √2/2 ≈ 0.7071:

```math
S=\begin{pmatrix}2&0&0&0\\0&1&0&0\\0&0&1&0\\0&0&0&1\end{pmatrix}
\qquad
R_z(45^\circ)=\begin{pmatrix}c&-s&0&0\\s&c&0&0\\0&0&1&0\\0&0&0&1\end{pmatrix}
```

**Sequence A:** M_A = R · S

```math
M_A=\begin{pmatrix}2c&-s&0&0\\2s&c&0&0\\0&0&1&0\\0&0&0&1\end{pmatrix}
=\begin{pmatrix}1.414&-0.707&0&0\\1.414&0.707&0&0\\0&0&1&0\\0&0&0&1\end{pmatrix}
```

**Sequence B:** M_B = S · R

```math
M_B=\begin{pmatrix}2c&-2s&0&0\\s&c&0&0\\0&0&1&0\\0&0&0&1\end{pmatrix}
=\begin{pmatrix}1.414&-1.414&0&0\\0.707&0.707&0&0\\0&0&1&0\\0&0&0&1\end{pmatrix}
```

M_A ≠ M_B. For example, the point (1, 0, 0) ends at (1.414, 1.414, 0) with A and at (1.414, 0.707, 0) with B.

The columns of the matrix are the images of the local axes:

- In **A**: (1.414, 1.414) · (−0.707, 0.707) = −1 + 1 = **0**. The axes stay perpendicular, so there is no angular deformation.
- In **B**: (1.414, 0.707) · (−1.414, 0.707) = −2 + 0.5 = **−1.5 ≠ 0**. The axes are no longer perpendicular, so there is a **shear**.

### An important detail in Unity

A **single** `Transform` stores position, rotation and scale separately and **always** composes them as **M = T · R · S** (scale first, then rotation, then translation), whatever the order of the lines in the script:

**Sequence A** (scale, then rotate):

```csharp
transform.localScale = new Vector3(2, 1, 1);
transform.Rotate(0, 0, 45);
```

**Sequence B** (rotate, then scale):

```csharp
transform.Rotate(0, 0, 45);
transform.localScale = new Vector3(2, 1, 1);
```

**Both give exactly the same result in Unity**, that of sequence A (R·S), because the final state of the Transform is the same: scale (2, 1, 1) and rotation (0, 0, 45).

To really get sequence B (S·R) in Unity a **hierarchy** is needed: a **parent** with scale (2, 1, 1) and a **child** rotated 45° in Z. Then `M_child_world = M_parent · M_child = S · R`, and the cube is seen deformed. This is also why `lossyScale` is "lossy": a non-uniform scale in the parent combined with a rotation in the child gives a shear that a scale vector cannot represent.

![Sequences A and B](docs/figures/exercise-03-a-and-b.png)

## 4. Global coordinates of P_local = (1, 1, 1) with Position (2, 0, −5) and Rotation (0, 90, 0)

**Unity function:** `Transform.TransformPoint`

```csharp
Vector3 globalPoint = transform.TransformPoint(new Vector3(1, 1, 1));
// The same with matrices:
Vector3 sameGlobalPoint = transform.localToWorldMatrix.MultiplyPoint3x4(new Vector3(1, 1, 1));
```

**By hand**, assuming scale (1, 1, 1) and no parent: `p_world = T · R_y(90°) · p_local`.

In Unity,

```math
R_y(\theta)=\begin{pmatrix}\cos\theta&0&\sin\theta\\0&1&0\\-\sin\theta&0&\cos\theta\end{pmatrix}
```

and with θ = 90°, (x, y, z) → (z, y, −x).

- Rotation: (1, 1, 1) → (1, 1, −1)
- Translation: (1, 1, −1) + (2, 0, −5) = **(3, 1, −6)**

The inverse operation is `transform.InverseTransformPoint(globalPoint)`.

## 5. Sphere of radius 1 partially clipped by the near clip plane

**Idea:** the primitive sphere of Unity has **radius 0.5**, so a radius of 1 needs **scale (2, 2, 2)**. The camera is at the origin looking at +Z and the sphere at (0, 0, 3), so it covers the interval [2, 4] in Z. A near plane between 2 and 4 cuts the sphere. `nearClipPlane = 2.5` removes the front cap.

**Why not 3:** with near = 3 the sphere is also clipped, but nothing is seen. From the origin, the part of the sphere that the camera sees, up to the contour, only reaches z = 3 − 1/3 ≈ 2.67. The plane at z = 3 removes it completely, and the back half that remains is seen from the inside. Those inner faces are discarded by *backface culling*. This is why near is below 2.67 and the material is double-sided (`_Cull = 0`, the same as *Render Face = Both* in URP Lit), so the inside is seen through the hole.

Script: [`Exercise05To06NearClip.cs`](src/Assets/Scripts/Exercise05To06NearClip.cs), which creates the sphere, places it and configures the frustum.

![Game view](docs/figures/exercise-05-game.png)
![Scene view](docs/figures/exercise-05-scene.png)

## 6. Sphere completely out of view, in front of the near plane

With the same scene (sphere in z ∈ [2, 4]), the near plane only has to be **farther than the farthest point of the sphere** (near > 4). The whole sphere is then between the camera and the near plane, outside the frustum, and it is not rendered:

```csharp
cam.nearClipPlane = 5f;   // near > 4: the sphere is completely outside
cam.farClipPlane = 100f;  // far must always be greater than near
```

![Game view](docs/figures/exercise-06-game.png)
![Scene view](docs/figures/exercise-06-scene.png)

## 7. Changing the FOV from code and the dolly zoom effect

**From code:** with the property `Camera.fieldOfView`, the **vertical** angle in degrees. It only has an effect in perspective:

```csharp
Camera.main.fieldOfView = 30f;
```

To work with the horizontal angle there are `Camera.VerticalToHorizontalFieldOfView` and `HorizontalToVerticalFieldOfView`.

**Dolly zoom ("Vertigo" effect)**

The visible height at a distance *d* is `h = 2·d·tan(FOV/2)`. If the FOV is reduced while the camera moves away following `d = h / (2·tan(FOV/2))`, the focused object **keeps the same size on screen**, but:

- The **background seems to come closer and grow**: the scene is **compressed in depth**.
- The **perspective distortion decreases**: the lines that converge to the vanishing point become more parallel, and the size differences between near and far objects shrink.
- In the limit (FOV → 0, d → ∞) it tends to an **orthographic projection**.
- The opposite (increasing the FOV and moving closer) pushes the background away and exaggerates the perspective.

The effect gives a feeling of disorientation and is used in cinema (Hitchcock's *Vertigo*, *Jaws*).

Script: [`Exercise07DollyZoom.cs`](src/Assets/Scripts/Exercise07DollyZoom.cs).

![Dolly zoom](docs/figures/exercise-07.gif)

## 8. Is the statement about "projecting to 2D space" with Orthographic correct?

**Not entirely.** The change is indeed made in the Inspector of the camera, in **Projection → Orthographic**, but the justification is wrong:

- **Both** projections, perspective and orthographic, project the 3D scene on the 2D plane of the screen. Perspective also "projects to 2D space".
- What changes is that orthographic is a **parallel projection**: the projection rays are parallel, there is **no foreshortening** (the size of an object does not depend on its distance to the camera) and parallel lines stay parallel. The frustum goes from a truncated pyramid to a **box**, defined by `orthographicSize` (half of the visible height) and the aspect.
- It is used in 2D games, isometric views, interfaces and technical drawings, but the scene is still 3D: the depth Z still exists and is used for the *z-buffer*.

**From C#:**

```csharp
Camera cam = Camera.main;
cam.orthographic = true;       // Projection = Orthographic
cam.orthographicSize = 5f;     // Half of the visible height, in world units
// Back to perspective:
cam.orthographic = false;
cam.fieldOfView = 60f;
```

Script with a button that switches between them: [`Exercise08Projection.cs`](src/Assets/Scripts/Exercise08Projection.cs).

![Perspective](docs/figures/exercise-08-perspective.png)
![Orthographic](docs/figures/exercise-08-orthographic.png)

## 9. Rotations using only `Quaternion`

```csharp
// a) 60° around the GLOBAL Y axis
Quaternion q = Quaternion.AngleAxis(60f, Vector3.up);
transform.rotation = q * transform.rotation;   // Multiplying on the left: global axis
// (transform.rotation * q would turn around the LOCAL Y axis of the object)

// b) Point the front axis (+Z, forward) at a target
Vector3 direction = target.position - transform.position;
transform.rotation = Quaternion.LookRotation(direction, Vector3.up);

// c) Smooth spherical interpolation between two orientations, with t from 0 to 1
transform.rotation = Quaternion.Slerp(startRotation, endRotation, Mathf.SmoothStep(0, 1, t));
// Alternative with constant angular speed:
transform.rotation = Quaternion.RotateTowards(transform.rotation, endRotation, degreesPerSecond * Time.deltaTime);
```

- `AngleAxis(θ, axis)` builds the quaternion q = (axis·sin(θ/2), cos(θ/2)).
- The order of the product decides whether the rotation is global or local: `q * rot` turns in world space and `rot * q` in local space.
- `Slerp` interpolates over the unit hypersphere: the angular speed is constant, and it avoids the *gimbal lock* and the deformations of interpolating Euler angles. `SmoothStep` softens the start and the end.

Script: [`Exercise09Quaternions.cs`](src/Assets/Scripts/Exercise09Quaternions.cs). In `Start` it rotates 60° in global Y and, when the **Start Slerp** button is pressed, it interpolates for 3 s until it looks at the target.

![Slerp towards the target](docs/figures/exercise-09.gif)

## 10. Perspective projection matrix of the last frame

```csharp
Camera cam = Camera.main;                 // With cam.orthographic == false
Matrix4x4 P = cam.projectionMatrix;       // OpenGL convention, independent of the platform
Matrix4x4 gpuP = GL.GetGPUProjectionMatrix(cam.projectionMatrix, false); // The one really sent to the GPU
Matrix4x4 previousVP = cam.previousViewProjectionMatrix; // P·V used in the previous frame
```

- `projectionMatrix` returns the matrix the camera uses to render. Read in `OnPostRender`, `LateUpdate` or at the end of the frame, it is that of the last rendered frame.
- `GL.GetGPUProjectionMatrix` adapts it to the real graphics API (Direct3D, Metal, Vulkan: Y flipped when rendering to a texture, Z in [0, 1] and *reversed-Z*). In shaders it is `UNITY_MATRIX_P`.
- It can also be built by hand with `Matrix4x4.Perspective(fov, aspect, near, far)`.

Form of the matrix (n = near, f = far):

```math
P_{persp}=\begin{pmatrix}
\dfrac{1}{aspect\cdot\tan(fov/2)}&0&0&0\\
0&\dfrac{1}{\tan(fov/2)}&0&0\\
0&0&-\dfrac{f+n}{f-n}&-\dfrac{2fn}{f-n}\\
0&0&-1&0
\end{pmatrix}
```

Example with FOV = 60°, aspect 16:9, near = 0.3 and far = 1000:

```
| 0.9743  0.0000   0.0000   0.0000 |
| 0.0000  1.7321   0.0000   0.0000 |
| 0.0000  0.0000  -1.0006  -0.6002 |
| 0.0000  0.0000  -1.0000   0.0000 |
```

**Result obtained** in the scene `Exercises10To13`, where the camera holds `Exercise10To13Matrices` with the cube as **Target Object**, after pressing **Dump matrices** (camera at (0, 1, −10), Game view in *Free Aspect*):

```
P (projectionMatrix) =
|    0.9036    0.0000    0.0000    0.0000 |
|    0.0000    1.7321    0.0000    0.0000 |
|    0.0000    0.0000   -1.0006   -0.6002 |
|    0.0000    0.0000   -1.0000    0.0000 |

P GPU (GL.GetGPUProjectionMatrix) =
|    0.9036    0.0000    0.0000    0.0000 |
|    0.0000    1.7321    0.0000    0.0000 |
|    0.0000    0.0000    0.0003    0.3001 |
|    0.0000    0.0000   -1.0000    0.0000 |
```

![Dump in perspective](docs/figures/exercise-10-perspective.png)

**Check against the formula:**

- P₁₁ = 1/tan(30°) = **1.7321**, so FOV = 60°.
- P₀₀ = 1.7321 / aspect = 0.9036, so **aspect ≈ 1.917**, that of the Game view in *Free Aspect*. This is why it is not the 0.9743 of the 16:9 example.
- P₂₂ = −(f+n)/(f−n) = −1.0006 and P₂₃ = −2fn/(f−n) = −0.6002, which match **near = 0.3 and far = 1000**.
- P₃₂ = −1, so w_clip = −z_view: the perspective division.
- The GPU version (Metal) uses ***reversed-Z*** with Z in [0, 1]: row 2 becomes n/(f−n) = 0.0003 and fn/(f−n) = 0.3001, so the near plane goes to 1 and the far plane to 0.

## 11. Orthographic projection matrix of the last frame

It is **the same property**. `Camera.projectionMatrix` returns the orthographic matrix when `cam.orthographic == true`:

```csharp
cam.orthographic = true;
Matrix4x4 P = cam.projectionMatrix;
Matrix4x4 gpuP = GL.GetGPUProjectionMatrix(cam.projectionMatrix, false);
// Built by hand:
float h = cam.orthographicSize, w = h * cam.aspect;
Matrix4x4 manualP = Matrix4x4.Ortho(-w, w, -h, h, cam.nearClipPlane, cam.farClipPlane);
```

Form (size = orthographicSize):

```math
P_{ortho}=\begin{pmatrix}
\dfrac{1}{size\cdot aspect}&0&0&0\\
0&\dfrac{1}{size}&0&0\\
0&0&-\dfrac{2}{f-n}&-\dfrac{f+n}{f-n}\\
0&0&0&1
\end{pmatrix}
```

Example with size = 5, aspect 16:9, near = 0.3 and far = 1000:

```
| 0.1125  0.0000   0.0000   0.0000 |
| 0.0000  0.2000   0.0000   0.0000 |
| 0.0000  0.0000  -0.0020  -1.0006 |
| 0.0000  0.0000   0.0000   1.0000 |
```

The last row is (0, 0, 0, 1), so **w = 1**: there is no perspective division.

**Result obtained** with the same script, pressing **-> Orthographic** and then **Dump matrices**:

```
P (projectionMatrix) =
|    0.1043    0.0000    0.0000    0.0000 |
|    0.0000    0.2000    0.0000    0.0000 |
|    0.0000    0.0000   -0.0020   -1.0006 |
|    0.0000    0.0000    0.0000    1.0000 |

P GPU (GL.GetGPUProjectionMatrix) =
|    0.1043    0.0000    0.0000    0.0000 |
|    0.0000    0.2000    0.0000    0.0000 |
|    0.0000    0.0000    0.0010    1.0003 |
|    0.0000    0.0000    0.0000    1.0000 |
```

![Dump in orthographic](docs/figures/exercise-11-orthographic.png)

**Check:**

- P₁₁ = 1/size = 0.2, so **size = 5**.
- P₀₀ = 1/(5 · 1.917) = **0.1043**, with the same aspect as in exercise 10.
- P₂₂ = −2/(f−n) = −0.0020 and P₂₃ = −(f+n)/(f−n) = −1.0006, with near = 0.3 and far = 1000.
- The last row is **(0, 0, 0, 1)**, so w = 1 and there is no perspective division.

**Remark:** in that same dump, `previousViewProjectionMatrix` still shows the **perspective** matrix, with Y flipped and *reversed-Z* because URP renders to a texture. It belongs to the **previous** frame, before the change to orthographic. The reliable way to get the projection of the last frame is therefore `projectionMatrix` / `GL.GetGPUProjectionMatrix`, read after rendering.

## 12. Local → world matrix

```csharp
Matrix4x4 M = transform.localToWorldMatrix;         // Local -> World, with the whole hierarchy of parents
Matrix4x4 inverseM = transform.worldToLocalMatrix;  // World -> Local
// Without a parent it is the same as:
Matrix4x4 sameM = Matrix4x4.TRS(transform.position, transform.rotation, transform.localScale);
// From a Renderer: GetComponent<Renderer>().localToWorldMatrix
```

In shaders it is `unity_ObjectToWorld` (`UNITY_MATRIX_M`). Columns 0–2 of the matrix are the local axes, already scaled, expressed in the world, and column 3 is the position.

**Result obtained** for the cube with Position (1, 0.5, 3), Rotation (0, 45, 0) and Scale (1, 2, 1):

```
M (localToWorldMatrix of Cube) =
|    0.7071    0.0000    0.7071    1.0000 |
|    0.0000    2.0000    0.0000    0.5000 |
|   -0.7071    0.0000    0.7071    3.0000 |
|    0.0000    0.0000    0.0000    1.0000 |
```

- Column 0 = local X axis = (cos 45°, 0, −sin 45°) · 1
- Column 1 = local Y axis = (0, 1, 0) · **2** (the scale)
- Column 2 = local Z axis = (sin 45°, 0, cos 45°) · 1
- Column 3 = position (1, 0.5, 3)

That is, M = T · R · S.

## 13. World → view matrix and the sign change of Z

```csharp
Matrix4x4 V = Camera.main.worldToCameraMatrix;         // World -> View (camera space)
Matrix4x4 inverseV = Camera.main.cameraToWorldMatrix;
```

In shaders it is `UNITY_MATRIX_V`.

**Why does the sign of Z change?** The **world** coordinate system of Unity is **left-handed**, and in it the camera looks at its **+Z** (`transform.forward`). The **view space** of Unity follows the **OpenGL convention** instead: it is **right-handed** and the camera looks at **−Z**. This is why `worldToCameraMatrix` includes a reflection of the Z axis:

```csharp
// Exact relation:
V == Matrix4x4.Scale(new Vector3(1, 1, -1)) * cam.transform.worldToLocalMatrix
```

Consequences:

- Everything **in front of** the camera has **negative z** in view space.
- The projection matrix is made for that convention: it has −1 in position [3,2], so w_clip = −z_view, which is positive for the visible points.
- `Exercise10To13Matrices.cs` prints `worldToCameraMatrix` and `cam.transform.worldToLocalMatrix`. Comparing them shows that **the third row has the opposite sign**.

**Result obtained** in the scene `Exercises10To13` (camera at (0, 1, −10), without rotation):

```
V (worldToCameraMatrix) =                 cam.transform.worldToLocalMatrix =
|  1.0000  0.0000   0.0000    0.0000 |    |  1.0000  0.0000  0.0000   0.0000 |
|  0.0000  1.0000   0.0000   -1.0000 |    |  0.0000  1.0000  0.0000  -1.0000 |
|  0.0000  0.0000  -1.0000  -10.0000 |    |  0.0000  0.0000  1.0000  10.0000 |
|  0.0000  0.0000   0.0000    1.0000 |    |  0.0000  0.0000  0.0000   1.0000 |
```

The **third row (row Z)** changes sign: (0, 0, 1, 10) becomes (0, 0, −1, −10). It is exactly the reflection `Scale(1, 1, −1)`. For example, the origin of the world, 10 units **in front of** the camera, is at z_view = **−10**.

![Both V matrices](docs/figures/exercise-13.png)

## 14. Script that computes the MVP and shows it in the console

> **Note on the order:** the statement writes `M * V * P`, which is the **order of application** (model, then view, then projection). Unity uses **column vectors** (`Matrix4x4 * Vector4`), so the real product is **MVP = P · V · M** and p_clip = P · V · M · p_local. `M·V·P` would be right with the row-vector convention of DirectX.

Script: [`Exercise14Mvp.cs`](src/Assets/Scripts/Exercise14Mvp.cs). In the scene `Exercise14` the Main Camera holds it with the cube as **Target Object**, and the computation runs in `Start`.

**Result obtained** (camera at (0, 1, −10); cube with Position (1, 0.5, 3), Rotation (0, 45, 0) and Scale (1, 2, 1)):

```
P =
|    0.5030    0.0000    0.0000    0.0000 |
|    0.0000    1.7321    0.0000    0.0000 |
|    0.0000    0.0000   -1.0006   -0.6002 |
|    0.0000    0.0000   -1.0000    0.0000 |

MVP = P·V·M =
|    0.3557    0.0000    0.3557    0.5030 |
|    0.0000    3.4641    0.0000   -0.8660 |
|   -0.7075    0.0000    0.7075   12.4076 |
|   -0.7071    0.0000    0.7071   13.0000 |

clip = (0.8587, 0.8660, 12.4076, 13.0000)  ndc = (0.0661, 0.0666, 0.9544)
```

![Console with the matrices](docs/figures/exercise-14-console.png)

**Check:**

- M and V are the same as in exercises 12 and 13.
- In P, P₀₀ = 0.5030 instead of 0.9036 because the Game view was wider in this run (aspect = 1.7321 / 0.5030 ≈ 3.44). The rest of P (FOV 60°, near 0.3, far 1000) is the same.
- The **last row of the MVP** is (−0.7071, 0, 0.7071, 13): row Z of V·M with the opposite sign, because the row (0, 0, −1, 0) of P makes w_clip = −z_view.
- The vertex (0.5, 0.5, 0.5) gives w = 13, its depth in front of the camera. Divided by w it is at (0.066, 0.067, 0.954) in NDC, inside the cube [−1, 1]³, so it is **visible** and close to the center of the screen, as the Game view shows.

## 15. Rotation in Start and the resulting local → world matrix

Script: [`Exercise15RotationOnStart.cs`](src/Assets/Scripts/Exercise15RotationOnStart.cs).

**What is expected:** before rotating, the 3×3 submatrix is the identity (times the scale) and column 4 is the position. After rotating, the 3×3 holds the rotation matrix (its columns are the new `right`, `up` and `forward` of the object, times the scale) and **the translation column does not change**.

For example, `rotation` = (0, 90, 0) on a cube at (0, 0.5, 0) with scale 1 would give:

```
| 0  0  1  0.0 |
| 0  1  0  0.5 |
|-1  0  0  0.0 |
| 0  0  0  1.0 |
```

**Result obtained.** The script was added to the **Main Camera**, which is also an object of the scene, at Position (0, 1, −10), with `rotation` = (0, 45, 30):

```
M before rotating =                         M after rotating (0, 45, 30) =
|  1.0000  0.0000  0.0000    0.0000 |       |  0.6124  -0.3536  0.7071    0.0000 |
|  0.0000  1.0000  0.0000    1.0000 |       |  0.5000   0.8660  0.0000    1.0000 |
|  0.0000  0.0000  1.0000  -10.0000 |       | -0.6124   0.3536  0.7071  -10.0000 |
|  0.0000  0.0000  0.0000    1.0000 |       |  0.0000   0.0000  0.0000    1.0000 |
```

**Check:**

- **The translation column does not change:** (0, 1, −10) before and after.
- Unity applies the Euler angles in the order Z, X, Y, so the 3×3 is R = R_y(45°) · R_z(30°):

```math
\begin{pmatrix}0.7071&0&0.7071\\0&1&0\\-0.7071&0&0.7071\end{pmatrix}
\begin{pmatrix}0.8660&-0.5&0\\0.5&0.8660&0\\0&0&1\end{pmatrix}=
\begin{pmatrix}0.6124&-0.3536&0.7071\\0.5&0.8660&0\\-0.6124&0.3536&0.7071\end{pmatrix}
```

  which matches the output.
- The columns are the new axes of the object in the world: right = (0.6124, 0.5, −0.6124), up = (−0.3536, 0.866, 0.3536) and forward = (0.7071, 0, 0.7071).
- As the camera is the rotated object, the Game view shows the scene tilted 30° and turned 45° to the right.

![Rotated camera](docs/figures/exercise-15.png)

## 16. Model matrix for Position (3, 1, 1), Rotation (0, 0, 0) and Scale (2, 2, 2)

M = T · R · S, with R = I:

```math
M=\begin{pmatrix}1&0&0&3\\0&1&0&1\\0&0&1&1\\0&0&0&1\end{pmatrix}
\begin{pmatrix}1&0&0&0\\0&1&0&0\\0&0&1&0\\0&0&0&1\end{pmatrix}
\begin{pmatrix}2&0&0&0\\0&2&0&0\\0&0&2&0\\0&0&0&1\end{pmatrix}
=\begin{pmatrix}2&0&0&3\\0&2&0&1\\0&0&2&1\\0&0&0&1\end{pmatrix}
```

Applied to the local point P = (0.5, 0.5, 0.5), in homogeneous coordinates (0.5, 0.5, 0.5, 1):

```math
M\cdot P=\begin{pmatrix}2\cdot0.5+3\\2\cdot0.5+1\\2\cdot0.5+1\\1\end{pmatrix}=\begin{pmatrix}4\\2\\2\\1\end{pmatrix}
```

**P_world = (4, 2, 2)**

In Unity, `transform.TransformPoint(new Vector3(0.5f, 0.5f, 0.5f))` returns (4, 2, 2).

## 17. Scene with a camera, a floor and three cubes, and a matrix debugger

![Scene view](docs/figures/exercise-17-scene.png)
![Game view](docs/figures/exercise-17-game.png)
![Console](docs/figures/exercise-17-console.png)

For each cube, [`Exercise17To19MatrixDebugger.cs`](src/Assets/Scripts/Exercise17To19MatrixDebugger.cs) applies M, V and P to a vertex, the perspective division and the viewport transform, and compares the result with `Camera.WorldToScreenPoint`.

**Results obtained** (local vertex (0.5, 0.5, 0.5); Game view in Full HD, 1920×1080):

```
V (worldToCameraMatrix) =                 P (perspective) =
|  1.0000  0.0000   0.0000    0.0000 |    |  0.9743  0.0000   0.0000   0.0000 |
|  0.0000  1.0000   0.0000   -3.0000 |    |  0.0000  1.7321   0.0000   0.0000 |
|  0.0000  0.0000  -1.0000  -10.0000 |    |  0.0000  0.0000  -1.0006  -0.6002 |
|  0.0000  0.0000   0.0000    1.0000 |    |  0.0000  0.0000  -1.0000   0.0000 |
```

The three M are pure translations: T(−2, 0.5, 0), T(0, 0.5, 3) and T(2, 0.5, 0).

| Cube | World | View | Clip | NDC | Screen (px) |
|---|---|---|---|---|---|
| Red | (−1.5, 1, 0.5) | (−1.5, −2, −10.5) | (−1.4614, −3.4641, 9.9061, 10.5) | (−0.1392, −0.3299, 0.9434) | (826.4, 361.8), depth 0.9717 |
| Green | (0.5, 1, 3.5) | (0.5, −2, −13.5) | (0.4871, −3.4641, 12.9079, 13.5) | (0.0361, −0.2566, 0.9561) | (994.6, 401.4), depth 0.9781 |
| Blue | (2.5, 1, 0.5) | (2.5, −2, −10.5) | (2.4357, −3.4641, 9.9061, 10.5) | (0.2320, −0.3299, 0.9434) | (1182.7, 361.8), depth 0.9717 |

In the three cases the computation (P·V·M) matches `Camera.WorldToScreenPoint` in x and y; in z, Unity gives the distance (10.5, 13.5, 10.5).

**Remarks:**

- The red and blue cubes are at the same depth, so they share w (10.5), the y in NDC and the y on screen. They are symmetric in x around the center, except for the +0.5 of the vertex.
- The green one is farther away (w = 13.5). Its NDC.z is greater (0.956) and its y in NDC is closer to 0: as it moves away, the point converges to the center of the image. It is the effect of the perspective.

## 18. Path of the vertex (0.5, 0.5, 0.5) of the red cube through the pipeline

Starting data (scene of exercise 17): red cube at (−2, 0.5, 0) with scale 1 and no rotation; camera at (0, 3, −10) with no rotation, FOV 60°, near 0.3, far 1000, screen 1920×1080 (aspect = 1.7778).

### Diagram

```mermaid
flowchart LR
    A["<b>Local / Object</b><br/>(0.5, 0.5, 0.5, 1)"] -- "M (localToWorld)" --> B["<b>World</b><br/>(-1.5, 1, 0.5, 1)"]
    B -- "V (worldToCamera)" --> C["<b>View / Camera</b><br/>(-1.5, -2, -10.5, 1)"]
    C -- "P (projection)" --> D["<b>Clip</b><br/>(-1.4614, -3.4641, 9.9061, 10.5)"]
    D -- "÷ w" --> E["<b>NDC</b><br/>(-0.1392, -0.3299, 0.9434)"]
    E -- "Viewport" --> F["<b>Screen</b><br/>(826.4, 361.8) px<br/>depth 0.9717"]
```

### Step by step

**1) Local → World** (matrix M = T(−2, 0.5, 0), because R = I and S = I)

```math
M=\begin{pmatrix}1&0&0&-2\\0&1&0&0.5\\0&0&1&0\\0&0&0&1\end{pmatrix},\quad
M\begin{pmatrix}0.5\\0.5\\0.5\\1\end{pmatrix}=\begin{pmatrix}-1.5\\1\\0.5\\1\end{pmatrix}
```

**2) World → View** (camera without rotation: its position is subtracted and Z is flipped)

```math
V=\begin{pmatrix}1&0&0&0\\0&1&0&-3\\0&0&-1&-10\\0&0&0&1\end{pmatrix},\quad
V\begin{pmatrix}-1.5\\1\\0.5\\1\end{pmatrix}=\begin{pmatrix}-1.5\\-2\\-10.5\\1\end{pmatrix}
```

The vertex is 1.5 to the left, 2 below the camera and 10.5 in front of it (negative z = in front).

**3) View → Clip** (perspective; 1/tan 30° = 1.7321)

- P00 = 1.7321 / 1.7778 = 0.9743
- P22 = −(1000.3)/(999.7) = −1.0006
- P23 = −2·1000·0.3/999.7 = −0.6002

```math
P=\begin{pmatrix}0.9743&0&0&0\\0&1.7321&0&0\\0&0&-1.0006&-0.6002\\0&0&-1&0\end{pmatrix}
```

```math
\text{clip}=P\begin{pmatrix}-1.5\\-2\\-10.5\\1\end{pmatrix}=
\begin{pmatrix}0.9743\cdot(-1.5)\\1.7321\cdot(-2)\\(-1.0006)(-10.5)-0.6002\\10.5\end{pmatrix}=
\begin{pmatrix}-1.4614\\-3.4641\\9.9061\\10.5\end{pmatrix}
```

The point is visible because −w ≤ x, y, z ≤ w.

**4) Clip → NDC** (perspective division by w = 10.5)

```math
\text{NDC}=(-1.4614,\,-3.4641,\,9.9061)/10.5=(-0.1392,\,-0.3299,\,0.9434)
```

All the components are in [−1, 1], so the point is inside the view volume.

**5) NDC → Viewport → Screen** (1920×1080, origin at the bottom left)

- Viewport: ((x+1)/2, (y+1)/2) = (0.4304, 0.3350)
- Screen: x = 0.4304 · 1920 = **826.4 px**, y = 0.3350 · 1080 = **361.8 px**
- Depth (depth buffer, [0, 1]) = (0.9434 + 1)/2 = **0.9717**

> `Camera.WorldToScreenPoint((-1.5, 1, 0.5))` returns (826.4, 361.8, **10.5**). Unity puts in z the distance to the camera in world units, not the normalized depth.

### Summary

| Space | Coordinates | What changed |
|---|---|---|
| Local | (0.5, 0.5, 0.5, 1) | top right back corner of the cube |
| World | (−1.5, 1, 0.5, 1) | the position of the cube is added |
| View | (−1.5, −2, −10.5, 1) | relative to the camera; Z flipped |
| Clip | (−1.4614, −3.4641, 9.9061, 10.5) | projected; w = depth distance |
| NDC | (−0.1392, −0.3299, 0.9434) | normalized cube [−1, 1]³ |
| Screen | (826.4, 361.8) px, depth 0.9717 | pixels |

The output of the script of exercise 17 for the red cube matches this computation **exactly**.

## 19. Changes in M, V and P when objects move, the camera rotates and the projection changes

![Initial state](docs/figures/exercise-19-0-initial.png)

The local vertex (0.5, 0.5, 0.5) of the **red cube** in each step (values of the script):

| Step | World | View | Clip | NDC | Screen (px) |
|---|---|---|---|---|---|
| 0. Initial | (−1.5, 1, 0.5) | (−1.5, −2, −10.5) | (−1.4614, −3.4641, 9.9061, 10.5) | (−0.1392, −0.3299, 0.9434) | (826.4, 361.8) |
| 1. Move +1 X | (−0.5, 1, 0.5) | (−0.5, −2, −10.5) | (−0.4871, −3.4641, 9.9061, 10.5) | (−0.0464, −0.3299, 0.9434) | (915.5, 361.8) |
| 2. Rotate cube 30° | (−0.3170, 1, 0.1830) | (−0.3170, −2, −10.1830) | (−0.3088, −3.4641, 9.5889, 10.1830) | (−0.0303, −0.3402, 0.9417) | (930.9, 356.3) |
| 3. Rotate camera 15° | (−0.3170, 1, 0.1830) | (−2.9417, −2, −9.7540) | (−2.8661, −3.4641, 9.1597, 9.7540) | (−0.2938, −0.3551, 0.9391) | (677.9, 348.2) |
| 4. Orthographic | (−0.3170, 1, 0.1830) | (−2.9417, −2, −9.7540) | (−0.3309, −0.4000, −0.9811, **1**) | (−0.3309, −0.4000, −0.9811) | (642.3, 324.0) |

Each operation only affects its own stage of the pipeline:

- Moving or rotating the cube changes **World** and what follows.
- Rotating the camera keeps World and changes **View** and what follows.
- Changing the projection keeps World and View and changes **Clip** and what follows.

### a) Moving the cube → the model matrix M changes

Only the **translation column** (m03, m13, m23) changes. The 3×3 does not.

| | Before | After +1 X (expected) | Obtained |
|---|---|---|---|
| m03 | −2 | **−1** | **−1.0000** |
| m13 | 0.5 | 0.5 | 0.5000 |
| m23 | 0 | 0 | 0.0000 |

The vertex in World goes from (−1.5, 1, 0.5) to (−0.5, 1, 0.5), and on screen it moves from x = 826.4 to **915.5 px**. V, P and the M of the green and blue cubes do not change.

![After moving](docs/figures/exercise-19-1-move.png)

### b) Rotating the cube 30° in Y → the 3×3 of M changes

With cos 30° = 0.8660 and sin 30° = 0.5, the 3×3 becomes:

```
|  0.8660  0  0.5000 |
|  0       1  0      |
| -0.5000  0  0.8660 |
```

The translation column does not change. The vertex in World is no longer just position + 0.5.

**M obtained after rotating**, with the cube already moved to x = −1:

```
|    0.8660    0.0000    0.5000   -1.0000 |
|    0.0000    1.0000    0.0000    0.5000 |
|   -0.5000    0.0000    0.8660    0.0000 |
|    0.0000    0.0000    0.0000    1.0000 |
```

It matches what was expected. The translation (−1, 0.5, 0) is kept and the vertex goes to World = (−1, 0.5, 0) + R_y(30°)·(0.5, 0.5, 0.5) = (−1 + 0.683, 1, −0.25 + 0.433) = **(−0.3170, 1, 0.1830)**.

![After rotating](docs/figures/exercise-19-2-rotate.png)

### c) Rotating the camera 15° in Y → the view matrix V changes

V is the inverse of the transformation of the camera, with Z flipped, so:

- The **3×3 of V** becomes the **inverse** rotation (−15°), with the sign of the third row changed.
- The **translation column of V** also changes, although the camera has not moved, because it is −Rᵀ·camera_position.
- **M does not change** for any cube, and **neither does P**. The cubes move on screen only because of V.

**V obtained, before and after rotating the camera 15° in Y:**

```
Before:                                     After:
|  1.0000  0.0000   0.0000    0.0000 |      |  0.9659  0.0000  -0.2588   -2.5882 |
|  0.0000  1.0000   0.0000   -3.0000 |      |  0.0000  1.0000   0.0000   -3.0000 |
|  0.0000  0.0000  -1.0000  -10.0000 |      | -0.2588  0.0000  -0.9659   -9.6593 |
|  0.0000  0.0000   0.0000    1.0000 |      |  0.0000  0.0000   0.0000    1.0000 |
```

- Row 0 = (cos 15°, 0, −sin 15°) and row 2 = −(sin 15°, 0, cos 15°): the inverse rotation with the sign of Z changed.
- Translation: −Rᵀ·(0, 3, −10) with Z negated, which gives **(−2.5882, −3, −9.6593)**.
- The vertex of the red cube stays at World (−0.3170, 1, 0.1830), but in View it goes to (−2.9417, −2, −9.7540) and on screen from x = 930.9 to **677.9 px**: when the camera turns right, the scene moves left.

![After turning the camera](docs/figures/exercise-19-3-camera.png)

### d) Perspective ↔ orthographic → the projection matrix P changes

| Element | Perspective (FOV 60, 16:9) | Orthographic (size 5, 16:9) | Meaning |
|---|---|---|---|
| P00 | 0.9743 = 1/(aspect·tan(fov/2)) | 0.1125 = 1/(size·aspect) | horizontal scale |
| P11 | 1.7321 = 1/tan(fov/2) | 0.2000 = 1/size | vertical scale |
| P22 | −1.0006 = −(f+n)/(f−n) | −0.0020 = −2/(f−n) | mapping of Z |
| P23 | −0.6002 = −2fn/(f−n) | −1.0006 = −(f+n)/(f−n) | offset of Z |
| P32 | **−1** | **0** | copies −z_view into w |
| P33 | **0** | **1** | w = 1 |

**Key differences:**

- In **perspective**, the last row is (0, 0, −1, 0), so **w_clip = −z_view**, the distance. Dividing by w makes far objects smaller (foreshortening), and the NDC depth is **not linear**: a lot of precision near and little far away.
- In **orthographic**, the last row is (0, 0, 0, 1), so **w = 1**: there is no perspective division, the size does not depend on the distance and the depth is **linear**.
- P00 and P11 depend on the FOV in perspective and on `orthographicSize` in orthographic.
- M and V do not change.

**P obtained (1920×1080):**

```
Perspective:                                Orthographic (size 5):
|  0.9743  0.0000   0.0000   0.0000 |       |  0.1125  0.0000   0.0000   0.0000 |
|  0.0000  1.7321   0.0000   0.0000 |       |  0.0000  0.2000   0.0000   0.0000 |
|  0.0000  0.0000  -1.0006  -0.6002 |       |  0.0000  0.0000  -0.0020  -1.0006 |
|  0.0000  0.0000  -1.0000   0.0000 |       |  0.0000  0.0000   0.0000   1.0000 |
```

They match the theoretical values of the table exactly.

With the orthographic projection, the vertex of the red cube has **w = 1** in Clip and is at **(−0.3309, −0.4000, −0.9811)** in NDC. Clip and NDC are the same because dividing by 1 changes nothing.

**Numerical consequences:**

- **y in NDC is −0.4 for the three cubes.** Their vertices share y_view (−2) and, without perspective, the y on screen no longer depends on the distance: −2 · 0.2 = −0.4. In perspective they were −0.3299 and −0.2566, different according to the depth. The screenshot shows the three cubes at the same height and with the same size.
- **The depth becomes linear.** NDC.z = −0.0020·(−9.754) − 1.0006 = −0.9811. The three vertices are close to −1 because they are very near the near plane compared with far = 1000. In perspective they were around 0.94.

![Orthographic view](docs/figures/exercise-19-4-orthographic.png)

## Other information

This work was made by:

- Adrián Castro Rodríguez
- Cristhian Adoney Cruz Delgado
- Michelangelo Da Cruz Bochicchio

_23 October 2026_
