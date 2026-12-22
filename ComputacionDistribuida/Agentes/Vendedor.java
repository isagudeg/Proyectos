package subasta;

import jade.core.Agent;
import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;

public class Vendedor extends Agent {

    private JFrame ventana;
    private DefaultTableModel modeloTabla;

    @Override
    protected void setup() {
        //iniciar GUI
        SwingUtilities.invokeLater(this::crearGUI);
    }

    private void crearGUI() {
        ventana = new JFrame("Vendedor - Subastas de libros");
        ventana.setSize(600, 400);
        ventana.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);

        //tabla de subastas
        modeloTabla = new DefaultTableModel(new Object[]{"Libro", "Precio", "Ganador", "Estado"}, 0);
        JTable tabla = new JTable(modeloTabla);
        ventana.add(new JScrollPane(tabla), BorderLayout.CENTER);

        JButton btnNueva = new JButton("Iniciar subasta");
        ventana.add(btnNueva, BorderLayout.SOUTH);

        btnNueva.addActionListener(new java.awt.event.ActionListener() {
            @Override
            public void actionPerformed(java.awt.event.ActionEvent e) {
                String libro = JOptionPane.showInputDialog("Libro:");
                int precio = Integer.parseInt(JOptionPane.showInputDialog("Precio de salida:"));
                int inc = Integer.parseInt(JOptionPane.showInputDialog("Incremento:"));

                //crear nueva fila en tabla
                modeloTabla.addRow(new Object[]{libro, precio, "", "Activa"});

                // Lanzar comportamiento de subasta (cada subasta comportamiento independiente), cada 10s
                addBehaviour(new ComportamientoSubasta(Vendedor.this, libro, precio, inc, 10000));
            }
        });

        ventana.setVisible(true);
    }

    // Actualizar GUI desde el comportamiento
    public void actualizarGUI(final String libro, final int precio, final String ganador, final String estado) {
        SwingUtilities.invokeLater(new Runnable() {
            @Override
            public void run() {
                for (int i = 0; i < modeloTabla.getRowCount(); i++) {
                    if (modeloTabla.getValueAt(i, 0).equals(libro)) {
                        modeloTabla.setValueAt(precio, i, 1); // actualizar precio
                        modeloTabla.setValueAt(ganador, i, 2); // actualizar ganador
                        modeloTabla.setValueAt(estado, i, 3); // actualizar estado
                        return;
                    }
                }
            }
        });
    }
}

