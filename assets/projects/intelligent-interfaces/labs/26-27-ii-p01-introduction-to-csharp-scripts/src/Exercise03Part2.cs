using UnityEngine;

public class Exercise03Part2 : MonoBehaviour
{
    public Vector3 spherePosition;

    void Start()
    {
        ShowPositionGetComponent();
    }

    void Update()
    {
        ShowPositionGetComponent();
    }

    private void ShowPositionGetComponent()
    {
        Transform transformComponent = GetComponent<Transform>();

        if (transformComponent != null)
        {
            spherePosition = transformComponent.position;
            Debug.Log("GetComponent position: " + spherePosition);
        }
    }
}
