using UnityEngine;

public class Exercise07DollyZoom : MonoBehaviour
{
    public Transform target;
    public float initialFov = 60f;
    public float finalFov = 10f;
    public float duration = 4f;

    Camera cam;
    float visibleHeight;

    void Start()
    {
        cam = GetComponent<Camera>();
        cam.fieldOfView = initialFov;
        float d = Vector3.Distance(transform.position, target.position);
        visibleHeight = 2f * d * Mathf.Tan(cam.fieldOfView * 0.5f * Mathf.Deg2Rad);
    }

    void Update()
    {
        float t = Mathf.PingPong(Time.time / duration, 1f);
        cam.fieldOfView = Mathf.Lerp(initialFov, finalFov, t);

        float d = visibleHeight / (2f * Mathf.Tan(cam.fieldOfView * 0.5f * Mathf.Deg2Rad));
        Vector3 dir = (transform.position - target.position).normalized;
        transform.position = target.position + dir * d;
        transform.LookAt(target);
    }

    void OnGUI()
    {
        GUI.Label(new Rect(10, 10, 400, 25), $"FOV = {cam.fieldOfView:F1}°   distance = {Vector3.Distance(transform.position, target.position):F2}");
    }
}
