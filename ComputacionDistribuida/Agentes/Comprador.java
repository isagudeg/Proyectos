package subasta;

import jade.core.Agent;
import jade.core.behaviours.CyclicBehaviour;
import jade.lang.acl.ACLMessage;
import jade.domain.DFService;
import jade.domain.FIPAAgentManagement.DFAgentDescription;
import jade.domain.FIPAAgentManagement.ServiceDescription;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.util.HashMap;
import java.util.Map;

public class Comprador extends Agent {

    private JFrame ventana; //ventana comprador
    private DefaultTableModel modeloTabla; //tabla comprador (libro, precio, estado)
    private Map<String, Integer> librosInteres; //clave: libro, valor: precio máximo

    String libro;
    int precioMax;

    @Override
    protected void setup() {

        librosInteres = new HashMap<>();
        Object[] args = getArguments(); //para los argumentos pasados por línea de comandos

        for (int i = 0; i < args.length; i += 2) { //de 2 en 2 porque los argumentos van en par libro y precio máximo
            libro = (String) args[i];
            precioMax = Integer.parseInt((String) args[i + 1]);
            librosInteres.put(libro, precioMax);
        }

        // registrar en el DF
        try {

            DFAgentDescription dfd = new DFAgentDescription();
            dfd.setName(getAID());

            ServiceDescription sd = new ServiceDescription();
            sd.setType("comprador-subasta");
            sd.setName(getLocalName());

            dfd.addServices(sd);
            DFService.register(this, dfd);

        } catch (Exception e) {
            e.printStackTrace();
        }
        
        //inciar GUI
        SwingUtilities.invokeLater(new Runnable() {
            @Override
            public void run() {
                crearGUI();
            }
        });

        // comportamiento ciclico entre mensajes, no termina
        addBehaviour(new CyclicBehaviour() {
            @Override
            public void action() {

                ACLMessage mensaje = receive();
                if (mensaje == null) {
                    block();  //si no hay mensaje, bloquea el comportamiento
                    return;
                }

                // CFP si aceptar o rechazar
                if (mensaje.getPerformative() == ACLMessage.CFP) {
                    String[] partes = mensaje.getContent().split(";");
                    String libro = partes[0];
                    int precio = Integer.parseInt(partes[1]);

                    // solo actuar si el libro está en mi interés
                    if (librosInteres.containsKey(libro)) {

                        //acepta si el libro le interesa y el precio es menor o igual al máximo
                        boolean acepta = precio <= librosInteres.get(libro);

                        //mensaje clp con true or false para decir si acepto o no
                        ACLMessage respuesta = mensaje.createReply();
                        respuesta.setPerformative(ACLMessage.PROPOSE);
                        respuesta.setContent(String.valueOf(acepta));
                        send(respuesta);

                        // actualizar GUI si acepto o no
                        if (acepta) {
                            actualizarTabla(libro, precio, "Acepto");
                        } else {
                            actualizarTabla(libro, precio, "Rechazo");
                        }
                    }
                    // Si el libro no está en librosInteres, no hacer nada
                }

                // INFORM con resultado final
                if (mensaje.getPerformative() == ACLMessage.INFORM) {

                    String[] partes = mensaje.getContent().split(";");
                    String libro = partes[0];
                    String ganador = partes[1]; //nombre del agente ganador

                    if (ganador.equals(getLocalName())) {
                        actualizarEstadoFinal(libro, "Ganado");
                    } else {
                        actualizarEstadoFinal(libro, "Perdido");
                    }
                }
            }
        });
    }


    // Crear GUI
    private void crearGUI() {
        ventana = new JFrame("Comprador - " + getLocalName());
        ventana.setSize(450, 300);
        ventana.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);

        //tabla de subastas
        modeloTabla = new DefaultTableModel(new Object[]{"Libro", "Precio", "Estado"}, 0);

        JTable tabla = new JTable(modeloTabla);
        ventana.add(new JScrollPane(tabla), BorderLayout.CENTER);

        ventana.setVisible(true);
    }

    // Actualizar tabla en GUI
    private void actualizarTabla(final String libro, final int precio, final String estado) {
        SwingUtilities.invokeLater(new Runnable() {
            @Override
            public void run() {
                for (int i = 0; i < modeloTabla.getRowCount(); i++) {
                    if (modeloTabla.getValueAt(i, 0).equals(libro)) {
                        modeloTabla.setValueAt(precio, i, 1); // actualizar precio
                        modeloTabla.setValueAt(estado, i, 2); // actualizar estado
                        return;
                    }
                }
                //si no existe, añadir nueva fila
                modeloTabla.addRow(new Object[]{libro, precio, estado});
            }
        });
    }

    // actualizar estado final en GUI
    private void actualizarEstadoFinal(final String libro, final String estadoFinal) {
        SwingUtilities.invokeLater(new Runnable() {
            @Override
            public void run() {
                for (int i = 0; i < modeloTabla.getRowCount(); i++) {
                    if (modeloTabla.getValueAt(i, 0).equals(libro)) {
                        modeloTabla.setValueAt(estadoFinal, i, 2); // ganado o perdido
                        return;
                    }
                }
            }
        });
    }

    @Override
    protected void takeDown() {
        try {
            DFService.deregister(this); //darse de baja en el DF cuando muere el agente
        } catch (Exception ignored) {}
    }
}

