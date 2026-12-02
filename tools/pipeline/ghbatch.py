import pickle, json, os
C = pickle.load(open('/opt/game/gb/cands.pkl', 'rb'))
CANDS = {n: C[n] for n in json.load(open(os.environ['RCB']))}
