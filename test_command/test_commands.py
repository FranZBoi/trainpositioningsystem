import can
import time

class MaerklinCANController:
    def __init__(self, channel='can0', bustype='socketcan'):
        """Initialise la connexion avec le bus CAN."""
        self.bus = can.interface.Bus(channel=channel, bustype=bustype)
        
    def send_command(self, command, dlc, data, response=False, hash_value=0):
        """
        Envoie une commande au format CAN à la CS3.
        
        Args:
            command (int): Code de commande (0x00 - 0xFF)
            dlc (int): Data Length Code (1-8)
            data (list): Données à envoyer (liste d'octets)
            response (bool): Bit de réponse attendue
            hash_value (int): Valeur de hash pour l'identification (16 bits)
        """
        # Construction de l'ID CAN
        prio = 0  # Priorité standard
        resp_bit = 1 if response else 0
        can_id = (prio << 17) | (command << 9) | (resp_bit << 8) | hash_value
        
        # S'assurer que les données sont complètes pour le DLC (padding)
        while len(data) < 8:
            data.append(0x00)  # Padding avec des zéros
            
        # Construction et envoi du message CAN
        message = can.Message(
            arbitration_id=can_id,
            data=data,
            is_extended_id=True,  # ID CAN étendu (29 bits)
            dlc=dlc
        )
        
        self.bus.send(message)
        
        # Attente d'une réponse si demandée
        if response:
            try:
                return self.bus.recv(timeout=1.0)  # Timeout de 1 seconde
            except Exception as e:
                print(f"Erreur en attente de réponse: {e}")
                return None
    
    # === COMMANDES SYSTÈME ===
    
    def system_stop(self):
        """Commande System Stopp (0x00) - Arrêt d'urgence."""
        command = 0x00
        dlc = 5
        sub_cmd = 0x00  # Sous-commande pour arrêt d'urgence
        data = [0x00, sub_cmd, 0x00, 0x00, 0x00]
        return self.send_command(command, dlc, data)
    
    def system_go(self):
        """Commande System Go (0x01) - Démarrage du système."""
        command = 0x00
        dlc = 5
        sub_cmd = 0x01  # Sous-commande pour démarrage
        data = [0x00, sub_cmd, 0x00, 0x00, 0x00]
        return self.send_command(command, dlc, data)
    
    def system_halt(self):
        """Commande System Halt (0x02) - Arrêt contrôlé."""
        command = 0x00
        dlc = 5
        sub_cmd = 0x02  # Sous-commande pour arrêt contrôlé
        data = [0x00, sub_cmd, 0x00, 0x00, 0x00]
        return self.send_command(command, dlc, data)
    
    # === COMMANDES LOCOMOTIVE ===
    
    def loco_speed(self, loc_id, speed=None):
        """
        Commande Lok Geschwindigkeit (0x04) - Contrôle de vitesse.
        
        Args:
            loc_id (int): ID de la locomotive (incluant le protocole)
            speed (int, optional): Vitesse (0-1000, None pour interroger)
        """
        command = 0x04  # Lok Geschwindigkeit
        
        # Conversion de l'ID de la locomotive en bytes
        loc_id_high = (loc_id >> 8) & 0xFF
        loc_id_low = loc_id & 0xFF
        
        if speed is None:
            # Interrogation de la vitesse
            dlc = 4
            data = [loc_id_high, loc_id_low, 0x00, 0x00]
        else:
            # Définition de la vitesse
            dlc = 6
            # Conversion de la vitesse en format 10 bits
            speed = min(1000, max(0, speed))  # Limiter entre 0 et 1000
            speed_high = (speed >> 8) & 0x03  # 2 bits de poids fort
            speed_low = speed & 0xFF          # 8 bits de poids faible
            data = [loc_id_high, loc_id_low, speed_high, speed_low]
        
        return self.send_command(command, dlc, data)
    
    def loco_direction(self, loc_id, direction=None):
        """
        Commande Lok Richtung (0x05) - Contrôle de direction.
        
        Args:
            loc_id (int): ID de la locomotive (incluant le protocole)
            direction (int, optional): 
                None: Interrogation
                0: Pas de changement
                1: Marche avant
                2: Marche arrière
                3: Inversion
        """
        command = 0x05  # Lok Richtung
        
        # Conversion de l'ID de la locomotive en bytes
        loc_id_high = (loc_id >> 8) & 0xFF
        loc_id_low = loc_id & 0xFF
        
        if direction is None:
            # Interrogation de la direction
            dlc = 4
            data = [loc_id_high, loc_id_low]
        else:
            # Définition de la direction
            dlc = 5
            data = [loc_id_high, loc_id_low, direction & 0xFF]
        
        return self.send_command(command, dlc, data)
    
    def loco_function(self, loc_id, function, value=None):
        """
        Commande Lok Funktion (0x06) - Contrôle des fonctions.
        
        Args:
            loc_id (int): ID de la locomotive (incluant le protocole)
            function (int): Numéro de fonction (0-31)
            value (int, optional): 
                None: Interrogation
                0: Désactivé
                1-31: Activé (avec niveau)
        """
        command = 0x06  # Lok Funktion
        
        # Conversion de l'ID de la locomotive en bytes
        loc_id_high = (loc_id >> 8) & 0xFF
        loc_id_low = loc_id & 0xFF
        
        if value is None:
            # Interrogation de l'état de la fonction
            dlc = 5
            data = [loc_id_high, loc_id_low, function & 0xFF]
        else:
            # Définition de l'état de la fonction
            dlc = 6
            data = [loc_id_high, loc_id_low, function & 0xFF, value & 0xFF]
        
        return self.send_command(command, dlc, data)
    
    # === COMMANDES ACCESSOIRES ===
    
    def accessory_switch(self, accessory_id, state, power=0):
        """
        Commande Zubehör Schalten (0x0B) - Contrôle des accessoires.
        
        Args:
            accessory_id (int): ID de l'accessoire
            state (int): État (0=droit/rouge, 1=dévié/vert)
            power (int): Alimentation (0=off, 1=on)
        """
        command = 0x0B  # Zubehör Schalten
        dlc = 6
        
        # Conversion de l'ID de l'accessoire en bytes
        acc_id_high = (accessory_id >> 8) & 0xFF
        acc_id_low = accessory_id & 0xFF
        
        # Construction de la commande
        data = [acc_id_high, acc_id_low, state & 0x01, power & 0x01]
        
        return self.send_command(command, dlc, data)
    
    # === COMMANDES FEEDBACK ===
    
    def s88_polling(self, module, contact=None):
        """
        Commande S88 Polling (0x10) - Interrogation des capteurs.
        
        Args:
            module (int): Numéro du module S88
            contact (int, optional): Numéro du contact (si None, interroge tout le module)
        """
        command = 0x10  # S88 Polling
        
        if contact is None:
            # Interrogation de tout le module
            dlc = 5
            data = [module & 0xFF, 0x00, 0x00, 0x00, 0x00]
        else:
            # Interrogation d'un contact spécifique
            dlc = 6
            data = [module & 0xFF, contact & 0xFF, 0x00, 0x00, 0x00, 0x00]
        
        return self.send_command(command, dlc, data, response=True)

    # === COMMANDES CONFIG ===
    
    def read_config(self, loc_id, cv_number):
        """
        Commande Read Config (0x07) - Lecture de la configuration.
        
        Args:
            loc_id (int): ID de la locomotive
            cv_number (int): Numéro du CV à lire
        """
        command = 0x07  # Read Config
        dlc = 6
        
        # Conversion de l'ID de la locomotive et du numéro de CV en bytes
        loc_id_high = (loc_id >> 8) & 0xFF
        loc_id_low = loc_id & 0xFF
        cv_high = (cv_number >> 8) & 0xFF
        cv_low = cv_number & 0xFF
        
        data = [loc_id_high, loc_id_low, cv_high, cv_low]
        
        return self.send_command(command, dlc, data, response=True)
    
    def write_config(self, loc_id, cv_number, value):
        """
        Commande Write Config (0x08) - Écriture de la configuration.
        
        Args:
            loc_id (int): ID de la locomotive
            cv_number (int): Numéro du CV à écrire
            value (int): Valeur à écrire
        """
        command = 0x08  # Write Config
        dlc = 8
        
        # Conversion de l'ID de la locomotive, du numéro de CV et de la valeur en bytes
        loc_id_high = (loc_id >> 8) & 0xFF
        loc_id_low = loc_id & 0xFF
        cv_high = (cv_number >> 8) & 0xFF
        cv_low = cv_number & 0xFF
        
        data = [loc_id_high, loc_id_low, cv_high, cv_low, value & 0xFF]
        
        return self.send_command(command, dlc, data)

    # Fonction utilitaire pour créer un ID de locomotive avec le protocole
    @staticmethod
    def create_loc_id(address, protocol):
        """
        Crée un ID de locomotive complet avec le protocole.
        
        Args:
            address (int): Adresse de la locomotive
            protocol (str): Protocole ('mfx', 'mm2', 'dcc', 'sx1')
        
        Returns:
            int: ID de locomotive complet
        """
        if protocol.lower() == 'mfx':
            return 0x4000 | (address & 0x3FFF)  # 0x4000 - 0x7FFF
        elif protocol.lower() == 'mm2':
            return address & 0x3FFF  # 0x0000 - 0x3FFF
        elif protocol.lower() == 'dcc':
            return 0xC000 | (address & 0x3FFF)  # 0xC000 - 0xFFFF
        elif protocol.lower() == 'sx1':
            return 0x0800 | (address & 0x07F)  # 0x0800 - 0x087F
        else:
            raise ValueError(f"Protocole inconnu: {protocol}")

# Exemple d'utilisation
if __name__ == "__main__":
    # Initialisation du contrôleur avec l'interface CAN
    # Remplacez 'can0' par votre interface CAN et 'socketcan' par le type de bus approprié 
    # (voir documentation python-can pour les options)
    controller = MaerklinCANController(channel='can0', bustype='socketcan')
    
    # Création d'un ID de locomotive (exemple pour une locomotive MM2 avec adresse 3)
    loco_id = controller.create_loc_id(72, 'dcc')
    
    # Démarrage du système
    controller.system_go()
    #time.sleep(1)  # Attente pour s'assurer que le système est prêt
    
    # Réglage de la vitesset    
    #controller.loco_speed(loco_id, 500)  # Vitesse à 50%
    """
    # Allumage des phares (généralement fonction 0)
    controller.loco_function(loco_id, 0, 1)
    
    # Contrôle d'un aiguillage
    controller.accessory_switch(1, 1)  # Aiguillage 1 en position déviée
    
    time.sleep(5)  # Attente de 5 secondes
    
    # Arrêt de la locomotive
    controller.loco_speed(loco_id, 0)
    """
    # Arrêt contrôlé du système
    controller.system_halt()            