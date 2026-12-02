# Reproduz as estatisticas do artigo a partir de results.json (gerado por mutate.py)
import json, statistics as st
from scipy.stats import wilcoxon
r=json.load(open('results.json')); valid=[x for x in r if x['status']!='compile_error']
killed=[x for x in valid if x['status']=='killed']
cdet=lambda x: 4 if (x['intro']<=4 and x['det']<=4) else 8
A=[x['det']-x['intro'] for x in killed]; B=[8-x['intro'] for x in killed]; C=[cdet(x)-x['intro'] for x in killed]
print('mutantes',len(valid),'detectados',len(killed),'escore',round(100*len(killed)/len(valid),1))
for n,L in (('A',A),('C',C),('B',B)): print(n,'media',round(st.mean(L),2),'mediana',st.median(L))
print('Wilcoxon B>A',wilcoxon(B,A,alternative='greater',zero_method='wilcox'))
print('Wilcoxon C>A',wilcoxon(C,A,alternative='greater',zero_method='wilcox'))
