using UnityEngine;

public class Exercise05 : MonoBehaviour
{
    private Rigidbody body;

    void Start()
    {
        body = GetComponent<Rigidbody>();
    }

    void FixedUpdate()
    {
        if (Input.GetKey(KeyCode.X))
        {
            body.AddForce(new Vector3(0f, 0f, -1f));
        }
    }
}
