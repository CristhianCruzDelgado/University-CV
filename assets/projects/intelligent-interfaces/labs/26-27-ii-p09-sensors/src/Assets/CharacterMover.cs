using UnityEngine;
using UnityEngine.InputSystem;

public class CharacterMover : MonoBehaviour
{
    [SerializeField] private Animator animator;
    [SerializeField] private Transform followCamera;
    private float maximumSpeed = 4f;
    private float deadZone = 0.1f;
    private float neutralTilt = -0.5f;
    [SerializeField] private float minimumLatitude = -90f;
    [SerializeField] private float maximumLatitude = 90f;
    [SerializeField] private float minimumLongitude = -180f;
    [SerializeField] private float maximumLongitude = 180f;
    [SerializeField] private float secondsToDie = 5f;
    [SerializeField] private float jumpThreshold = 0.8f;
    private bool isInsideArea = false;
    private bool isDead = false;
    private float timeOutside = 0f;
    private float nextJumpTime = 0f;
    private Vector3 gravity;
    private Vector3 cameraOffset;

    private void Awake()
    {
        // The child model (Player-URP) brings the control scripts of the RFA package
        // (Movement + CharacterController, Aiming, Combat...). They overwrite the
        // position and rotation set on "Character", so they are disabled.
        foreach (MonoBehaviour script in GetComponentsInChildren<MonoBehaviour>())
        {
            if (script.GetType().Namespace == "Retro.ThirdPersonCharacter")
            {
                script.enabled = false;
            }
        }

        CharacterController controller = GetComponentInChildren<CharacterController>();
        if (controller != null)
        {
            controller.enabled = false;
        }

        // The Animator that moves the model is the one of Player-URP: it has an Avatar
        // and a controller.
        // The one of "Character" has no Avatar and animates nothing, so it is disabled.
        // The one of the FBX (RFA_Model) has an Avatar but no controller: it is ignored.
        animator = FindAnimator(transform);
        Animator ownAnimator = GetComponent<Animator>();
        if (ownAnimator != null && ownAnimator != animator)
        {
            ownAnimator.enabled = false;
        }
    }

    public static Animator FindAnimator(Transform root)
    {
        foreach (Animator candidate in root.GetComponentsInChildren<Animator>())
        {
            if (candidate.avatar != null && candidate.runtimeAnimatorController != null)
            {
                return candidate;
            }
        }
        return root.GetComponentInChildren<Animator>();
    }

    private void Start()
    {

        if (followCamera != null)
        {
            cameraOffset = followCamera.position - transform.position;
        }

        gravity = Input.acceleration;
    }

    private void Update()
    {
        CheckArea();
        CheckJump();
        CheckAttack();
        Move();
    }

    private void LateUpdate()
    {
        if (followCamera != null)
        {
            followCamera.position = transform.position + cameraOffset;
        }
    }

    private void CheckArea()
    {
        if (Input.location.status != LocationServiceStatus.Running)
        {
            isInsideArea = false;
            return;
        }

        LocationInfo location = Input.location.lastData;

        isInsideArea = location.latitude >= minimumLatitude &&
                       location.latitude <= maximumLatitude &&
                       location.longitude >= minimumLongitude &&
                       location.longitude <= maximumLongitude;

        if (isInsideArea)
        {
            timeOutside = 0f;

            if (isDead)
            {
                Revive();
            }
        }
        else
        {
            timeOutside += Time.deltaTime;

            if (!isDead && timeOutside > secondsToDie)
            {
                Die();
            }
        }
    }

    private void Die()
    {
        isDead = true;
        animator.ResetTrigger("Attack");
        animator.ResetTrigger("Jump");
        animator.SetTrigger("Death");
    }

    private void Revive()
    {
        isDead = false;
        animator.ResetTrigger("Death");
        animator.Play("Idle", 0, 0f);
    }

    private void Move()
    {
        float sideways = 0f;
        float forward = 0f;

        if (isInsideArea)
        {
            // Input.acceleration uses the axes of the phone in portrait. In LandscapeLeft
            // the x axis of the screen is the -y axis of the device.
            sideways = ApplyDeadZone(-Input.acceleration.y);
            forward = ApplyDeadZone(-(Input.acceleration.z - neutralTilt));
        }

        Vector3 movement = new Vector3(sideways, 0f, forward);
        movement = Vector3.ClampMagnitude(movement, 1f);

        transform.Translate(movement * maximumSpeed * Time.deltaTime);

        animator.SetFloat("InputX", movement.x);
        animator.SetFloat("InputY", movement.z);
    }

    private float ApplyDeadZone(float value)
    {
        if (Mathf.Abs(value) < deadZone)
        {
            return 0f;
        }

        return value;
    }

    private void CheckJump()
    {
        gravity = Vector3.Lerp(gravity, Input.acceleration, 2f * Time.deltaTime);

        float peak = Vector3.Dot(Input.acceleration - gravity, gravity.normalized);

        if (Time.time < nextJumpTime)
        {
            return;
        }

        if (peak > jumpThreshold && isInsideArea)
        {
            animator.SetTrigger("Jump");
            nextJumpTime = Time.time + 1f;
        }
        else if (peak < -jumpThreshold)
        {
            nextJumpTime = Time.time + 0.5f;
        }
    }

    private void CheckAttack()
    {
        // With the Input System enabled, Input.GetTouch may not receive the touches:
        // the touchscreen of the Input System is read and, as a fallback, the click
        // (Android turns the touch into a click, which also works in the editor).
        bool isTouched = (Touchscreen.current != null &&
                      Touchscreen.current.primaryTouch.press.wasPressedThisFrame) ||
                     Input.GetMouseButtonDown(0);

        if (isTouched && !isDead)
        {
            animator.SetTrigger("Attack");
        }
    }
}
