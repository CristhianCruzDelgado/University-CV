using UnityEngine;

public class Exercise05To06NearClip : MonoBehaviour
{
    public enum Mode { PartiallyClipped, OutOfView }
    public Mode mode = Mode.PartiallyClipped;
    public float sphereDistance = 3f;

    Camera cam;
    Transform sphere;

    void Start()
    {
        cam = GetComponent<Camera>();
        cam.transform.SetPositionAndRotation(Vector3.zero, Quaternion.identity);

        sphere = GameObject.CreatePrimitive(PrimitiveType.Sphere).transform;
        sphere.name = "SphereRadius1";
        sphere.position = new Vector3(0, 0, sphereDistance);
        sphere.localScale = Vector3.one * 2f;

        Material m = sphere.GetComponent<Renderer>().material;
        m.SetFloat("_Cull", 0f);   // 0 = Cull Off
        m.color = new Color(1f, 0.55f, 0.1f);
    }

    void Update()
    {
        float farZ = sphereDistance + 1f;

        if (mode == Mode.PartiallyClipped)
            cam.nearClipPlane = sphereDistance - 0.5f;
        else
            cam.nearClipPlane = farZ + 1f;

        cam.farClipPlane = 100f;
    }

    void OnGUI()
    {
        GUI.Label(new Rect(10, 10, 600, 25),
            $"Mode: {mode} | near = {cam.nearClipPlane} | far = {cam.farClipPlane} | sphere in z∈[{sphereDistance-1}, {sphereDistance+1}]");
    }
}
