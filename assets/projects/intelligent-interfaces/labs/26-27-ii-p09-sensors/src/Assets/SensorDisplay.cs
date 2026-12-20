using TMPro;
using UnityEngine;
using UnityEngine.Android;
using UnityEngine.InputSystem;

public class SensorDisplay : MonoBehaviour
{
    [SerializeField] private TMP_Text output;
    private float refreshInterval = 0.2f;
    private const string StepPermission = "android.permission.ACTIVITY_RECOGNITION";
    private string text;

    private void Start()
    {
        Screen.sleepTimeout = SleepTimeout.NeverSleep;

        RequestPermissions();
        InvokeRepeating(nameof(Refresh), 0f, refreshInterval);
    }

    private void Refresh()
    {
        EnableSensors();
        StartLocation();
        ShowValues();
    }

    private void RequestPermissions()
    {
        if (Application.platform == RuntimePlatform.Android)
        {
            string[] permissions =
            {
                Permission.CoarseLocation,
                Permission.FineLocation,
                StepPermission
            };
            Permission.RequestUserPermissions(permissions);
        }
    }

    private bool HasPermission(string permission)
    {
        if (Application.platform != RuntimePlatform.Android)
        {
            return true;
        }

        return Permission.HasUserAuthorizedPermission(permission);
    }

    private void EnableSensors()
    {
        Enable(Accelerometer.current);
        Enable(UnityEngine.InputSystem.Gyroscope.current);
        Enable(GravitySensor.current);
        Enable(AttitudeSensor.current);
        Enable(LinearAccelerationSensor.current);
        Enable(MagneticFieldSensor.current);
        Enable(LightSensor.current);
        Enable(PressureSensor.current);
        Enable(ProximitySensor.current);
        Enable(HumiditySensor.current);
        Enable(AmbientTemperatureSensor.current);

        if (HasPermission(StepPermission))
        {
            Enable(StepCounter.current);
        }
    }

    private void Enable(InputDevice sensor)
    {
        if (sensor != null && !sensor.enabled)
        {
            InputSystem.EnableDevice(sensor);
        }
    }

    private void StartLocation()
    {
        bool isStopped = Input.location.status == LocationServiceStatus.Stopped ||
                       Input.location.status == LocationServiceStatus.Failed;

        if (isStopped && HasPermission(Permission.FineLocation))
        {
            Input.location.Start();
            Input.compass.enabled = true;
        }
    }

    private void ShowValues()
    {
        text = "";

        ShowAccelerometer();
        ShowGyroscope();
        ShowGravity();
        ShowAttitude();
        ShowLinearAcceleration();
        ShowMagneticField();
        ShowLight();
        ShowPressure();
        ShowProximity();
        ShowHumidity();
        ShowTemperature();
        ShowSteps();
        ShowCompassAndGps();

        output.text = text;
    }

    private void WriteReading(string title, string value)
    {
        text += "<b>" + title + "</b>\n";
        text += value + "\n";
    }

    private string FormatVector(Vector3 v)
    {
        return "X " + v.x.ToString("F2") +
               "   Y " + v.y.ToString("F2") +
               "   Z " + v.z.ToString("F2");
    }

    private void ShowAccelerometer()
    {
        string value = "Not available";

        if (Accelerometer.current != null)
        {
            value = FormatVector(Accelerometer.current.acceleration.ReadValue());
        }

        WriteReading("Accelerometer (g)", value);
    }

    private void ShowGyroscope()
    {
        string value = "Not available";

        if (UnityEngine.InputSystem.Gyroscope.current != null)
        {
            value = FormatVector(UnityEngine.InputSystem.Gyroscope.current.angularVelocity.ReadValue());
        }

        WriteReading("Gyroscope (rad/s)", value);
    }

    private void ShowGravity()
    {
        string value = "Not available";

        if (GravitySensor.current != null)
        {
            value = FormatVector(GravitySensor.current.gravity.ReadValue());
        }

        WriteReading("Gravity (g)", value);
    }

    private void ShowAttitude()
    {
        string value = "Not available";

        if (AttitudeSensor.current != null)
        {
            Quaternion q = AttitudeSensor.current.attitude.ReadValue();

            value = "(" + q.x.ToString("F2") + ", " + q.y.ToString("F2") + ", " +
                    q.z.ToString("F2") + ", " + q.w.ToString("F2") + ")\n" +
                    FormatVector(q.eulerAngles); // The same data in degrees.
        }

        WriteReading("Attitude (quaternion / Euler)", value);
    }

    private void ShowLinearAcceleration()
    {
        string value = "Not available";

        if (LinearAccelerationSensor.current != null)
        {
            value = FormatVector(LinearAccelerationSensor.current.acceleration.ReadValue());
        }

        WriteReading("Linear acceleration (g)", value);
    }

    private void ShowMagneticField()
    {
        string value = "Not available";

        if (MagneticFieldSensor.current != null)
        {
            value = FormatVector(MagneticFieldSensor.current.magneticField.ReadValue());
        }

        WriteReading("Magnetic field (µT)", value);
    }

    private void ShowLight()
    {
        string value = "Not available";

        if (LightSensor.current != null)
        {
            value = LightSensor.current.lightLevel.ReadValue().ToString("F1");
        }

        WriteReading("Light (lux)", value);
    }

    private void ShowPressure()
    {
        string value = "Not available";

        if (PressureSensor.current != null)
        {
            value = PressureSensor.current.atmosphericPressure.ReadValue().ToString("F2");
        }

        WriteReading("Pressure (hPa)", value);
    }

    private void ShowProximity()
    {
        string value = "Not available";

        if (ProximitySensor.current != null)
        {
            value = ProximitySensor.current.distance.ReadValue().ToString("F1");
        }

        WriteReading("Proximity (cm)", value);
    }

    private void ShowHumidity()
    {
        string value = "Not available";

        if (HumiditySensor.current != null)
        {
            value = HumiditySensor.current.relativeHumidity.ReadValue().ToString("F1");
        }

        WriteReading("Relative humidity (%)", value);
    }

    private void ShowTemperature()
    {
        string value = "Not available";

        if (AmbientTemperatureSensor.current != null)
        {
            value = AmbientTemperatureSensor.current.ambientTemperature.ReadValue().ToString("F1");
        }

        WriteReading("Ambient temperature (°C)", value);
    }

    private void ShowSteps()
    {
        string value = "Not available";

        if (StepCounter.current != null)
        {
            if (HasPermission(StepPermission))
            {
                value = StepCounter.current.stepCounter.ReadValue().ToString();
            }
            else
            {
                value = "No permission";
            }
        }

        WriteReading("Step counter", value);
    }

    private void ShowCompassAndGps()
    {
        if (Input.location.status != LocationServiceStatus.Running)
        {
            WriteReading("Compass and GPS", "Waiting for the location (" + Input.location.status + ")");
            return;
        }

        LocationInfo gps = Input.location.lastData;

        WriteReading("Compass (° from geographic north)",
                 Input.compass.trueHeading.ToString("F1"));

        WriteReading("GPS (latitude, longitude, altitude)",
                 gps.latitude.ToString("F6") + ", " +
                 gps.longitude.ToString("F6") + ", " +
                 gps.altitude.ToString("F1") + " m");
    }

    private void OnDestroy()
    {
        Input.compass.enabled = false;
        Input.location.Stop();
    }
}
