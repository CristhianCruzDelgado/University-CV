using UnityEngine;

public class Exercise09Part1 : MonoBehaviour
{
    public float speed = 2f;

    void Update()
    {
        MoveCube();
    }

    private void MoveCube()
    {
        float horizontalInput = Input.GetAxis("Horizontal");
        float verticalInput = Input.GetAxis("Vertical");
        float deltaX = horizontalInput * speed;
        float deltaZ = verticalInput * speed;
        transform.Translate(deltaX, 0.0f, deltaZ);
    }
}
