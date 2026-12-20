using UnityEngine;

public class Exercise14Mvp : MonoBehaviour
{
    public Transform targetObject;
    public Camera cam;

    void Start()
    {
        if (cam == null) cam = Camera.main;

        Matrix4x4 M = targetObject.localToWorldMatrix;
        Matrix4x4 V = cam.worldToCameraMatrix;
        Matrix4x4 P = cam.projectionMatrix;

        Matrix4x4 MVP = P * V * M;

        Debug.Log(MatrixFormatter.Format(M, "M") + MatrixFormatter.Format(V, "V") + MatrixFormatter.Format(P, "P") + MatrixFormatter.Format(MVP, "MVP = P·V·M"));

        Vector4 clip = MVP * new Vector4(0.5f, 0.5f, 0.5f, 1f);
        Vector3 ndc = new Vector3(clip.x, clip.y, clip.z) / clip.w;
        Debug.Log($"clip = {MatrixFormatter.Format(clip)}  ndc = {MatrixFormatter.Format(ndc)}");
    }
}
