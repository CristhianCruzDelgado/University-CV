using UnityEngine;

public class Exercise09Part2 : MonoBehaviour
{
    public float speed = 2f;

    void Update()
    {
        MoveSphere();
    }

    private void MoveSphere()
    {
        float deltaX = 0f;
        float deltaZ = 0f;

        if (Input.GetKey(KeyCode.W))
        {
            deltaZ += speed;
        }
        if (Input.GetKey(KeyCode.S))
        {
            deltaZ -= speed;
        }
        if (Input.GetKey(KeyCode.D))
        {
            deltaX += speed;
        }
        if (Input.GetKey(KeyCode.A))
        {
            deltaX -= speed;
        }

        transform.Translate(deltaX, 0f, deltaZ);
    }
}
