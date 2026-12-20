using UnityEngine;
using UnityEngine.Android;

public class FaceNorth : MonoBehaviour
{
    [SerializeField] private Animator animator;
    private Quaternion targetRotation;
    private float smoothing = 5f;

    private void Start()
    {
        Screen.orientation = ScreenOrientation.LandscapeLeft;
        Screen.sleepTimeout = SleepTimeout.NeverSleep;

        RequestPermissions();

        animator = CharacterMover.FindAnimator(transform);
        animator.applyRootMotion = false;
        Input.compass.enabled = true;
        animator.Play("Idle");

        targetRotation = transform.rotation;
    }

    private void Update()
    {
        StartLocation();
        UpdateNorth();
        Rotate();
    }

    private void RequestPermissions()
    {
        if (Application.platform == RuntimePlatform.Android)
        {
            string[] permissions =
            {
                Permission.CoarseLocation,
                Permission.FineLocation
            };
            Permission.RequestUserPermissions(permissions);
        }
    }

    private bool HasPermission()
    {
        if (Application.platform != RuntimePlatform.Android)
        {
            return true;
        }

        return Permission.HasUserAuthorizedPermission(Permission.FineLocation);
    }

    private void StartLocation()
    {
        bool isStopped = Input.location.status == LocationServiceStatus.Stopped ||
                       Input.location.status == LocationServiceStatus.Failed;

        if (isStopped && HasPermission())
        {
            Input.location.Start();
            Input.compass.enabled = true;
        }
    }

    private void UpdateNorth()
    {
        if (Input.location.status == LocationServiceStatus.Running)
        {
            // trueHeading is already measured from the top of the screen in the
            // current orientation (LandscapeLeft), so it is used as it is.
            targetRotation = Quaternion.Euler(0f, -Input.compass.trueHeading, 0f);
        }
    }

    private void Rotate()
    {
        transform.rotation = Quaternion.Slerp(transform.rotation, targetRotation, smoothing * Time.deltaTime);
    }
}
