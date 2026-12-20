using UnityEngine;

public class CylinderProximityNotifier : MonoBehaviour
{
    public delegate void CollisionAction();
    public static event CollisionAction OnCubeApproachedReference;
    private Rigidbody cubeRigidbody;
    private float proximityThreshold = 2f;
    private bool eventEmitted = false;

    void FixedUpdate()
    {
        GameObject cubeObject = GameObject.FindGameObjectWithTag("cube");
        if (cubeObject != null)
        {
            cubeRigidbody = cubeObject.GetComponent<Rigidbody>();
            Rigidbody referenceRigidbody = GetComponent<Rigidbody>();
            if (!eventEmitted &&
                cubeRigidbody != null &&
                referenceRigidbody != null)
            {
                float distance = Vector3.Distance(cubeRigidbody.position,
                                                  referenceRigidbody.position);

                if (distance < proximityThreshold)
                {
                    eventEmitted = true;
                    OnCubeApproachedReference?.Invoke();
                }
            }
        }
    }
}
