import networkx as nx
import matplotlib.pyplot as plt

def crear_fat_tree(k):
    G = nx.Graph()

    pods = k
    agg_por_pod = k // 2
    edge_por_pod = k // 2
    core_switches = (k // 2) ** 2

    # Crear switches core
    core = []
    for i in range(core_switches):
        switch_core = f"Core_{i}"
        core.append(switch_core)
        G.add_node(switch_core)

    # Crear pods
    for pod in range(pods):
        switches_agg = []
        switches_edge = []

        # Agregación
        for i in range(agg_por_pod):
            agg = f"Agg_{pod}_{i}"
            switches_agg.append(agg)
            G.add_node(agg)
        
        # Acceso
        for i in range(edge_por_pod):
            edge = f"Edge_{pod}_{i}"
            switches_edge.append(edge)
            G.add_node(edge)

        # Conexiones Agregación-Core
        for i, agg in enumerate(switches_agg):
            for j in range(k // 2):
                indice_core = i * (k // 2) + j
                G.add_edge(agg, core[indice_core])

        # Conexiones Agregación-Acceso
        for agg in switches_agg:
            for edge in switches_edge:
                G.add_edge(agg, edge)

        # Conexiones Acceso-Hosts
        for edge in switches_edge:
            for h in range(k // 2):
                host = f"Host_{pod}_{edge}_{h}"
                G.add_node(host)
                G.add_edge(edge, host)

    return G

# Crear y mostrar el grafo
k = 4
fat_tree = crear_fat_tree(k)

pos = nx.spring_layout(fat_tree, seed=42)  # Layout bonito
plt.figure(figsize=(12, 8))
nx.draw(fat_tree, pos, with_labels=True, node_size=500, node_color="lightblue", font_size=8)
plt.title("Topología Fat Tree (k=4)")
plt.show()
