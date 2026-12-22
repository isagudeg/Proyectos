package subasta;

import jade.core.behaviours.TickerBehaviour;
import jade.core.AID;
import jade.lang.acl.ACLMessage;
import jade.domain.DFService;
import jade.domain.FIPAAgentManagement.DFAgentDescription;
import jade.domain.FIPAAgentManagement.ServiceDescription;

import java.util.ArrayList;
import java.util.List;

public class ComportamientoSubasta extends TickerBehaviour {

    private String libro;
    private int precioActual;
    private int precioSalida;
    private int incremento;
    private Vendedor vendedor;
    private boolean rebajado;

    public ComportamientoSubasta(Vendedor vendedor, String libro, int precioSalida, int incremento, long periodo) {
        super(vendedor, periodo);
        this.vendedor = vendedor;
        this.libro = libro;
        this.precioActual = precioSalida;
        this.precioSalida = precioSalida;
        this.incremento = incremento;
        this.rebajado = false;
    }

    // Método para buscar compradores dinámicamente en el DF
    private List<AID> buscarCompradores() {
        List<AID> lista = new ArrayList<>();
        try {
            DFAgentDescription template = new DFAgentDescription();
            ServiceDescription sd = new ServiceDescription();
            sd.setType("comprador-subasta");
            template.addServices(sd);

            DFAgentDescription[] resultado = DFService.search(myAgent, template);
            for (DFAgentDescription dfd : resultado) {
                lista.add(dfd.getName());
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return lista;
    }

    //cada 10 seg, cada ronda de la subasta
    @Override
    protected void onTick() {
        // buscar compradores dinámicamente
        List<AID> compradores = buscarCompradores();

        if (compradores.isEmpty()) {
            return; // ningún comprador disponible
        }

        // Enviar CFP
        ACLMessage cfp = new ACLMessage(ACLMessage.CFP);
        for (AID c : compradores) {
            cfp.addReceiver(c);
        }
        cfp.setContent(libro + ";" + precioActual); //mensaje: libro;precioActual
        myAgent.send(cfp);

        // Recoger respuestas
        List<String> interesados = new ArrayList<>();
        long timeout = System.currentTimeMillis() + 10000; // 10s de espera
        while (System.currentTimeMillis() < timeout) {
            ACLMessage respuesta = myAgent.receive();
            if (respuesta != null && respuesta.getPerformative() == ACLMessage.PROPOSE) { //si el comprador está interesado
                if (Boolean.parseBoolean(respuesta.getContent())) { //contenido: true/false
                    interesados.add(respuesta.getSender().getLocalName()); //añadir a interesados
                }
            } else {
                block(100); //esperar antes de volver a comprobar
            }
        }

        // Lógica de la subasta
        if (interesados.isEmpty()) { //ningún interesado
            if (precioActual == precioSalida) {
                //Primera ronda sin interesados: fin sin ganador
                vendedor.actualizarGUI(libro, precioActual, "", "Finalizada");
                stop();
            } else {
                //Rebajar precio al de la ronda anterior
                precioActual -= incremento;
                rebajado = true;
                vendedor.actualizarGUI(libro, precioActual, "", "Activa");
            }
        } else {
            String ganador = "";
            if (rebajado || interesados.size() == 1) {
                //Si see ha rebajado el precio gana el primero que acepta
                ganador = interesados.get(0);
                vendedor.actualizarGUI(libro, precioActual, ganador, "Finalizada");
                stop();
            } else {
                //Varios interesados se incrementar precio
                precioActual += incremento;
                vendedor.actualizarGUI(libro, precioActual, "", "Activa");
            }

            // INFORM a los compradores sobre resultado
            if (!ganador.isEmpty()) {
                for (AID c : compradores) {
                    ACLMessage inform = new ACLMessage(ACLMessage.INFORM);
                    inform.addReceiver(c);
                    inform.setContent(libro + ";" + ganador);
                    myAgent.send(inform);
                }
            }
        }
    }
}
