using UnityEngine;

public class Exercise07 : MonoBehaviour
{
    void Update()
    {
        CheckFireInput();
    }

    private void CheckFireInput()
    {
        if (Input.GetButtonDown("Fire1"))
        {
            Debug.Log("BANG! ... fire button: (Fire1)");
        }
    }
}
