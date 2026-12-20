using UnityEngine;

public class Exercise09Quaternions : MonoBehaviour
{
    public Transform target;
    public float slerpDuration = 3f;

    Quaternion startRotation, endRotation;
    float t;
    bool isTurning;

    void Start()
    {
        Quaternion q60 = Quaternion.AngleAxis(60f, Vector3.up);
        transform.rotation = q60 * transform.rotation;

        startRotation = transform.rotation;
        endRotation = Quaternion.LookRotation(target.position - transform.position, Vector3.up);
    }

    void Update()
    {
        if (!isTurning) return;

        t = Mathf.Clamp01(t + Time.deltaTime / slerpDuration);
        float smoothProgress = Mathf.SmoothStep(0f, 1f, t);
        transform.rotation = Quaternion.Slerp(startRotation, endRotation, smoothProgress);
    }

    void OnGUI()
    {
        string text = !isTurning ? "Start Slerp" : (t < 1f ? "Turning..." : "Restart");
        if (GUI.Button(new Rect(10, 10, 200, 30), text))
        {
            if (!isTurning) isTurning = true;
            else if (t >= 1f) { t = 0f; transform.rotation = startRotation; }
        }
        GUI.Label(new Rect(10, 45, 500, 25),
            $"Angle to the target: {Quaternion.Angle(transform.rotation, endRotation):F1}°   t = {t:F2}");
    }
}
