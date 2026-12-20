using UnityEngine;

public class Exercise08Projection : MonoBehaviour
{
    Camera cam;
    void Start() => cam = GetComponent<Camera>();

    void OnGUI()
    {
        if (GUI.Button(new Rect(10, 10, 220, 30), cam.orthographic ? "Switch to perspective" : "Switch to orthographic"))
        {
            cam.orthographic = !cam.orthographic;
            if (cam.orthographic) cam.orthographicSize = 5f;
        }
    }
}
