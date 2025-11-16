  import java.util.ArrayList;
import java.util.List;

// Clase abstracta Producto
abstract class Producto {
    private String nombre;
    private double precio;
    
    public Producto(String nombre, double precio) {
        this.nombre = nombre;
        this.precio = precio;
    }
    
    public abstract void mostrarInfo();
    
    public String getNombre() { return nombre; }
    public double getPrecio() { return precio; }
}

// Subclase Electronico
class Electronico extends Producto {
    private String marca;
    
    public Electronico(String nombre, double precio, String marca) {
        super(nombre, precio);
        this.marca = marca;
    }
    
    @Override
    public void mostrarInfo() {
        System.out.println("Electrónico: " + getNombre() + " - Marca: " + marca + " - Precio: $" + getPrecio());
    }
}

// Subclase Alimento
class Alimento extends Producto {
    private String fechaCaducidad;
    
    public Alimento(String nombre, double precio, String fechaCaducidad) {
        super(nombre, precio);
        this.fechaCaducidad = fechaCaducidad;
    }
    
    @Override
    public void mostrarInfo() {
        System.out.println("Alimento: " + getNombre() + " - Caduca: " + fechaCaducidad + " - Precio: $" + getPrecio());
    }
}

// Clase principal
public class Main {
    public static void main(String[] args) {
        System.out.println("=== SISTEMA DE INVENTARIOS ===");
        
        List<Producto> inventario = new ArrayList<>();
        
        // Polimorfismo: tratamos todos como Producto
        inventario.add(new Electronico("Laptop", 1500.0, "Dell"));
        inventario.add(new Alimento("Leche", 2.5, "2024-12-31"));
        inventario.add(new Electronico("Smartphone", 800.0, "Samsung"));
        
        // Mostrar información polimórfica
        for (Producto producto : inventario) {
            producto.mostrarInfo();  // Llamada polimórfica
        }
        
        System.out.println("=== DEMOSTRACIÓN COMPLETADA ===");
    }
}
  

       
