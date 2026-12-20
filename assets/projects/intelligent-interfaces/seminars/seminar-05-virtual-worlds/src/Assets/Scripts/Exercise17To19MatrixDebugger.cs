using UnityEngine;

public class Exercise17To19MatrixDebugger : MonoBehaviour
{
    public Transform redCube, greenCube, blueCube;
    public Vector3 localVertex = new Vector3(0.5f, 0.5f, 0.5f);

    Camera cam;
    Vector2 scroll;
    string text = "";
    static Texture2D background;

    void Start()
    {
        cam = GetComponent<Camera>();
        DumpMatrices("Initial state");
    }

    string Pipeline(Transform cube)
    {
        Matrix4x4 M = cube.localToWorldMatrix;
        Matrix4x4 V = cam.worldToCameraMatrix;
        Matrix4x4 P = cam.projectionMatrix;

        Vector4 local = new Vector4(localVertex.x, localVertex.y, localVertex.z, 1f);
        Vector4 world = M * local;
        Vector4 view  = V * world;
        Vector4 clip  = P * view;
        Vector3 ndc   = new Vector3(clip.x, clip.y, clip.z) / clip.w;
        Vector3 screen = new Vector3(
            (ndc.x + 1f) * 0.5f * cam.pixelWidth,
            (ndc.y + 1f) * 0.5f * cam.pixelHeight,
            (ndc.z + 1f) * 0.5f
        );
        Vector3 unityScreen = cam.WorldToScreenPoint(world);

        return $"=== {cube.name} ===\n" + MatrixFormatter.Format(M, "M") +
               $"Local : {MatrixFormatter.Format(local)}\n" +
               $"World : {MatrixFormatter.Format(world)}\n" +
               $"View  : {MatrixFormatter.Format(view)}\n" +
               $"Clip  : {MatrixFormatter.Format(clip)}\n" +
               $"NDC   : {MatrixFormatter.Format(ndc)}\n" +
               $"Screen: {MatrixFormatter.Format(screen)}   (WorldToScreenPoint: {MatrixFormatter.Format(unityScreen)})\n\n";
    }

    void DumpMatrices(string reason)
    {
        text = $"##### {reason} #####  (screen {cam.pixelWidth}x{cam.pixelHeight})\n" +
                MatrixFormatter.Format(cam.worldToCameraMatrix, "V (worldToCameraMatrix)") +
                MatrixFormatter.Format(cam.projectionMatrix, $"P ({(cam.orthographic ? "orthographic" : "perspective")})") + "\n" +
                Pipeline(redCube) + Pipeline(greenCube) + Pipeline(blueCube);
        Debug.Log(text);
    }

    void OnGUI()
    {
        GUILayout.BeginArea(new Rect(10, 10, 230, 260));
        if (GUILayout.Button("Move red cube +1 X")) { redCube.Translate(1, 0, 0, Space.World); DumpMatrices("Red cube moved +1 X"); }
        if (GUILayout.Button("Rotate red cube 30° Y"))  { redCube.Rotate(0, 30, 0, Space.World); DumpMatrices("Red cube rotated 30° Y"); }
        if (GUILayout.Button("Rotate camera 15° Y")) { transform.Rotate(0, 15, 0, Space.World);  DumpMatrices("Camera rotated 15° Y"); }
        if (GUILayout.Button(cam.orthographic ? "Projection -> Perspective" : "Projection -> Orthographic"))
        {
            cam.orthographic = !cam.orthographic;
            DumpMatrices("Projection changed to " + (cam.orthographic ? "orthographic" : "perspective"));
        }
        if (GUILayout.Button("Dump again"))        DumpMatrices("Manual dump");
        GUILayout.EndArea();

        // Dark translucent background, so the text reads over the sky or the objects
        if (background == null)
        {
            background = new Texture2D(1, 1);
            background.SetPixel(0, 0, new Color(0f, 0f, 0f, 0.75f));
            background.Apply();
        }
        Vector2 textSize = GUI.skin.label.CalcSize(new GUIContent(text));
        GUI.DrawTexture(new Rect(245, 5, Mathf.Min(textSize.x + 20, Screen.width - 250), Mathf.Min(textSize.y + 20, Screen.height - 10)), background);

        GUILayout.BeginArea(new Rect(250, 10, Screen.width - 260, Screen.height - 20));
        scroll = GUILayout.BeginScrollView(scroll);
        GUILayout.Label(text);
        GUILayout.EndScrollView();
        GUILayout.EndArea();
    }
}
