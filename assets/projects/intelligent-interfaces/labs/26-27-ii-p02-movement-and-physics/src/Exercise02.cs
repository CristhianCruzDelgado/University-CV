using UnityEngine;

public class Exercise02 : MonoBehaviour
{
    private Renderer objectRenderer;

    void Start()
    {
        objectRenderer = GetComponent<Renderer>();
    }

    private void OnCollisionEnter(Collision collision)
    {
        DisplayCollisionGameObjectNameOnConsole(collision.gameObject.name);
        UpdateCurrentColorToRandom();
    }

    private void UpdateCurrentColorToRandom()
    {
        float r = Random.Range(0f, 1f);
        float g = Random.Range(0f, 1f);
        float b = Random.Range(0f, 1f);
        objectRenderer.material.color = new Color(r, g, b);
    }

    private void DisplayCollisionGameObjectNameOnConsole(string name)
    {
        Debug.Log("Collision with: " + name);
    }
}
