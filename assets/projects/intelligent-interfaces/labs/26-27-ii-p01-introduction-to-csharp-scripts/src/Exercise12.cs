using UnityEngine;

public class Exercise12 : MonoBehaviour
{
    public Transform sphereTransform;
    public float speed = 3f;

    void Update()
    {
        LookAndFollowSphere();
    }

    private void LookAndFollowSphere()
    {
        if (sphereTransform == null)
        {
            return;
        }

        transform.LookAt(sphereTransform);
        Vector3 displacement = Vector3.forward * speed * Time.deltaTime;
        transform.Translate(displacement, Space.Self);
    }
}
