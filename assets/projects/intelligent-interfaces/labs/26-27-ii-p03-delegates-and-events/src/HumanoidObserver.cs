using UnityEngine;

public class HumanoidObserver : MonoBehaviour
{
    private Transform currentTarget;
    private float speed = 1f;
    private float epsilon = 1f;
    private bool shouldMove = false;

    void Update()
    {
        MoveTowardsTarget();
    }

    private void MoveTowardsTarget()
    {
        if (shouldMove && currentTarget != null)
        {
            UpdatePosition();
            StopIfHumanoidsReachedTarget();
        }
    }

    private void UpdatePosition()
    {
        Vector3 direction = currentTarget.position - transform.position;
        transform.position += direction.normalized * speed * Time.deltaTime;
    }

    private void StopIfHumanoidsReachedTarget()
    {
        if (Vector3.Distance(transform.position, currentTarget.position) <
            epsilon)
        {
            shouldMove = false;
        }
    }

    void OnEnable()
    {
        HumanoidNotifier.OnCubeCollidedHumanoidRed +=
            HandleCubeHitHumanoidRed;
        HumanoidNotifier.OnCubeCollidedHumanoidGreen +=
            HandleCubeHitHumanoidGreen;
    }

    void OnDisable()
    {
        HumanoidNotifier.OnCubeCollidedHumanoidRed -=
            HandleCubeHitHumanoidRed;
        HumanoidNotifier.OnCubeCollidedHumanoidGreen -=
            HandleCubeHitHumanoidGreen;
    }

    private void HandleCubeHitHumanoidRed()
    {
        if (IsRedHumanoid())
        {
            GameObject greenShield =
                GameObject.FindGameObjectWithTag("green-shield");
            if (greenShield != null)
            {
                currentTarget = greenShield.transform;
                shouldMove = true;
            }
        }
    }

    private bool IsRedHumanoid()
    {
        return gameObject.CompareTag("red-humanoid");
    }

    private void HandleCubeHitHumanoidGreen()
    {
        if (IsGreenHumanoid())
        {
            GameObject targetShield =
                GameObject.FindGameObjectWithTag("target-green-shield");
            StartMovingTowards(targetShield);
        }
    }

    private void StartMovingTowards(
        GameObject target)
    {
        if (target != null)
        {
            currentTarget = target.transform;
            shouldMove = true;
        }
    }

    private bool IsGreenHumanoid()
    {
        return gameObject.CompareTag("green-humanoid");
    }

    void OnCollisionEnter(Collision collision)
    {
        if (IsRedHumanoid() || IsGreenHumanoid())
        {
            ChangeColor(Color.blue);
        }
    }

    private void ChangeColor(Color newColor)
    {
        MeshRenderer meshRenderer = GetComponent<MeshRenderer>();
        if (meshRenderer != null)
        {
            meshRenderer.material.color = newColor;
        }
    }
}
