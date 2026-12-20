using UnityEngine;

public class Exercise01 : MonoBehaviour
{
    private Rigidbody body;
    private Vector3 direction;

    void Start()
    {
        body = GetComponent<Rigidbody>();
    }

    void Update()
    {
        UpdateDirection();
    }

    private void FixedUpdate()
    {
        // The vertical velocity belongs to gravity.
        body.linearVelocity = new Vector3(
            direction.x, body.linearVelocity.y, direction.z);
    }

    private void UpdateDirection()
    {
        float xAxisVelocity = Input.GetAxisRaw("Horizontal");
        float zAxisVelocity = Input.GetAxisRaw("Vertical");
        direction = new Vector3(xAxisVelocity, 0f, zAxisVelocity).normalized;
    }
}
