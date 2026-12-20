using UnityEngine;

public class Exercise10To13Matrices : MonoBehaviour
{
    public Transform targetObject;
    Camera cam;
    string text = "";

    void Start() => cam = GetComponent<Camera>();

    void OnGUI()
    {
        if (GUI.Button(new Rect(10, 10, 200, 30), "Dump matrices")) DumpMatrices();
        if (GUI.Button(new Rect(220, 10, 200, 30), cam.orthographic ? "-> Perspective" : "-> Orthographic"))
            cam.orthographic = !cam.orthographic;
        GUI.Label(new Rect(10, 50, 900, 900), text);
    }

    void DumpMatrices()
    {
        Matrix4x4 P = cam.projectionMatrix;
        Matrix4x4 Pgpu = GL.GetGPUProjectionMatrix(cam.projectionMatrix, false);
        Matrix4x4 previousViewProjection = cam.previousViewProjectionMatrix;

        Matrix4x4 M = targetObject.localToWorldMatrix;

        Matrix4x4 V = cam.worldToCameraMatrix;
        Matrix4x4 cameraWorldToLocal = cam.transform.worldToLocalMatrix;

        text =
            $"Projection ({(cam.orthographic ? "ORTHOGRAPHIC" : "PERSPECTIVE")})\n" + MatrixFormatter.Format(P, "P (projectionMatrix)") +
            MatrixFormatter.Format(Pgpu, "P GPU (GL.GetGPUProjectionMatrix)") +
            MatrixFormatter.Format(previousViewProjection, "previousViewProjectionMatrix") +
            MatrixFormatter.Format(M, "M (localToWorldMatrix of " + targetObject.name + ")") +
            MatrixFormatter.Format(V, "V (worldToCameraMatrix)") +
            MatrixFormatter.Format(cameraWorldToLocal, "cam.transform.worldToLocalMatrix (without the Z flip)");
        Debug.Log(text);
    }
}
