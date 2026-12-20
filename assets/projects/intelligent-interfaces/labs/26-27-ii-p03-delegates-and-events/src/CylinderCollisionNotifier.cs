using UnityEngine;

public class CylinderCollisionNotifier : MonoBehaviour
{
    public delegate void CollisionAction();
    public static event CollisionAction OnCubeCollided;

    void OnCollisionEnter(Collision collision)
    {
        if (collision.gameObject.CompareTag("cube"))
        {
            NotifyEvent();
        }
    }

    private void NotifyEvent()
    {
        OnCubeCollided?.Invoke();
    }
}
