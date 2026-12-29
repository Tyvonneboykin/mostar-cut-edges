import sys, networkx as nx
def mo(G):
    d=dict(nx.all_pairs_shortest_path_length(G)); t=0
    for u,v in G.edges():
        a=sum(1 for w in G if d[u][w]<d[v][w]); b=sum(1 for w in G if d[v][w]<d[u][w]); t+=abs(a-b)
    return t
if __name__=="__main__":
    for s in sys.argv[1:]:
        G=nx.from_graph6_bytes(s.encode()); print(s, mo(G), sorted(G.edges()), [G.degree(v) for v in G])
