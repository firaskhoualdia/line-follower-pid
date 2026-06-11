# line-follower-pid
**Un contrôleur PD pour un robot suiveur de ligne**

### **Configuration**

Un programme conçu pour le microcontrôleur ESP32 en C++ afin de piloter un robot suiveur de ligne basé sur l’algorithme de contrôle [PID].

### **Algorithme de contrôle**

La logique de contrôle repose sur le célèbre PID (Proportionnel, Intégral, Dérivé), bien que j’aie jugé préférable de n’utiliser que les termes P et D. Le contrôleur fonctionne en calculant l’écart par rapport à la ligne noire à l’aide d’un réseau de capteurs. Le résultat obtenu est appelé **erreur**. Nous multiplions ensuite cette erreur par les coefficients **Kp** (Proportionnel) et **Kd** (Dérivé) afin d’obtenir la **valeur de correction**, qui constitue l’entrée en temps réel des moteurs.

### **Preview**
<img width="500px" align="left" alt="L298 N" src="https://github.com/user-attachments/assets/c6ad2e36-c58e-44bc-881b-f8912e8c9bc5" />

