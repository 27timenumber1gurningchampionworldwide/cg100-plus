#!/usr/bin/env python3
"""Where the expected values of Chemistry's Edexcel and OCR A cases (sci_chem_cases.py, those with board=) come from.
Each case is worked out here from the definition, with Python's floats (or SymPy where an equation has to be solved), the data sheets'
constants typed in from the documents, never from what CG100+ says. The figures of an answer are given by hand: those of the least
exact value of the question.
    tests/v210chem_check.py        compares: every such case is here and has these answers
    tests/v210chem_check.py -w     writes them (tests/sci_chem_cases.py has them between its two marks)"""
import sys
from math import exp, log, log10, sqrt
E, O, B = 'Edexcel', 'OCR', ['Edexcel', 'OCR']
R, P = 'R', 'P'
W = []
def sf(v, n, unit=''):
    """v to n figures, as text; n=-2: 2 decimal places"""
    if n < 0: t = '%.*f' % (-n, v)
    elif v == 0: t = '0'
    else:
        e = int(('%.*e' % (n - 1, v)).split('e')[1])
        t = '%.*f' % (max(n - 1 - e, 0), round(v, n - 1 - e)) if -3 <= e < 7 else '%.*fx10%d' % (n - 1, float(('%.*e' % (n - 1, v)).split('e')[0]), e)
    return t + (' ' + unit if unit else '')
def case(board, form, vals, want, **more): W.append((form, vals, want, dict(more, board=board)))
# the data sheets: Edexcel's Data Booklet (issue 2) p1 and p6, OCR's Data Sheet for Chemistry A (2020) p2 and p4
NA, VM, SHC = 6.02e23, 24.0, 4.18
RG = {E: 8.31, O: 8.314}
Ar = dict(H=1.0, C=12.0, N=14.0, O=16.0, F=19.0, Na=23.0, Mg=24.3, Al=27.0, S=32.1, Cl=35.5, K=39.1, Ca=40.1, Fe=55.8, Cu=63.5, Zn=65.4, Br=79.9, Mo=95.9, Ag=107.9, I=126.9)
def M(**n): return sum(Ar[k] * v for k, v in n.items())

#--- Amounts ---------------------------------------------------------------------------------------------------------
case(E, 'Moles', 'Moles=0.0250', {'Number of particles': sf(.0250 * NA, 3)}, zero='Moles')
case(O, 'Moles', 'Mass=1.38; Mr=Na', {'Moles': sf(1.38 / 23, 3, 'mol'), 'Number of particles': sf(1.38 / 23 * NA, 3)}, work=['NA'], unit='Mass=0.00138 kg; Mr=Na', miss='Mr=Na')
case(O, 'Moles', 'Number of p=3.01e21', {'Moles': sf(3.01e21 / NA, 3, 'mol')}, bad='Number of p=-3')
case(E, 'Moles', 'Number of p=9.03e22; Mr=CO2', {'Moles': sf(9.03e22 / NA, 3, 'mol'), 'Mass': sf(9.03e22 / NA * M(C=1, O=2), 3, 'g')})
case(B, 'Moles', 'Mass=5.00; Mr=(NH4)2MoO4', {'Moles': sf(5 / M(N=2, H=8, Mo=1, O=4), 3, 'mol')})
case(O, 'Ideal Gas pV=nRT', 'Pressure=100 kPa; Volume=2.50 dm3; Temp=298 K', {'Moles of gas': sf(1e5 * 2.5e-3 / 8.314 / 298, 3, 'mol')}, work=['8.314'], unit='Pressure=100000 Pa; Volume=0.00250 m3; Temp=25 \u00b0C', zero='Temp')
case(O, 'Ideal Gas pV=nRT', 'Volume=1.00 dm3; Temp=300 K; Moles=0.0500', {'Pressure': sf(.05 * 8.314 * 300 / 1e-3 / 1000, 3, 'kPa')}, miss='Volume=1.00 dm3; Temp=300 K')
case(O, 'Ideal Gas pV=nRT', 'Pressure=101 kPa; Temp=350 K; Moles=0.120', {'Volume of gas': sf(.12 * 8.314 * 350 / 101e3 * 1000, 3, 'dm3')}, bad='Pressure=-101 kPa; Temp=350 K; Moles=0.120')
case(O, 'Ideal Gas pV=nRT', 'Pressure=120 kPa; Volume=0.850 dm3; Moles=0.0400', {'Temperature': sf(120e3 * .85e-3 / .04 / 8.314, 3, 'K')})
case(O, 'Ideal Gas pV=nRT', 'Pressure=100 kPa; Volume=85.0 cm3; Temp=371 K; Mass=0.215', {'Moles of gas': sf(1e5 * 85e-6 / 8.314 / 371, 3, 'mol'), 'Mr of gas': sf(.215 * 8.314 * 371 / 1e5 / 85e-6, 3)})
case(E, 'Mr from a Formula', 'Formula=Ce(SO4)2', {'Mr': sf(140 + 2 * (32.1 + 64), 4)}, miss='')        # Ce 140 on this sheet, 140.1 on AQA's
case(O, 'Mr from a Formula', 'Formula=UF6', {'Mr': sf(238.1 + 6 * 19, 4)})
case(O, 'Mr from a Formula', 'Formula=GdCl3', {'Mr': sf(157.2 + 3 * 35.5, 4)})
case(E, 'Mr from a Formula', 'Formula=Nd2O3', {'Mr': sf(2 * 144 + 48, 4)})
case(E, 'Mr from a Formula', 'Formula=TmBr3', {'Mr': sf(169 + 3 * 79.9, 4)})
g = 'Another=Yes; Gas in=1; Other in=2; '
n = .276 / M(Na=1, H=1, C=1, O=3)
case(O, 'Gas Volume (24 dm3)', g + 'Mass of other=0.276 g; Mr of other=NaHCO3', {'Volume of gas': sf(n / 2 * VM, 3, 'dm3'), 'Moles of gas': sf(n / 2, 3, 'mol')}, zero='Gas in', miss=g + 'Mr of other=NaHCO3')
case(E, 'Gas Volume (24 dm3)', 'Another=Yes; Gas in=3; Other in=2; Moles of other=0.0200', {'Volume of gas': sf(.03 * VM, 3, 'dm3')}, bad='Another=Yes; Gas in=-3; Other in=2; Moles of other=0.0200')
case(E, 'Gas Volume (24 dm3)', 'Volume of gas=480 cm3; Another=Yes; Gas in=1; Other in=1; Mr of other=Mg', {'Mass of other': sf(.48 / VM * 24.3, 3, 'g')}, unit='Volume of gas=0.480 dm3; Another=Yes; Gas in=1; Other in=1; Mr of other=Mg')
case(O, 'Gas Volume (24 dm3)', 'Volume of gas=360 cm3; Another=Yes; Gas in=3; Other in=2; Mass of other=0.270 g', {'Mr of other': sf(.27 / (.36 / VM * 2 / 3), 3)})
case(B, 'Gas Volume (24 dm3)', 'Volume of gas=1.20 dm3; Mr of gas=CO2', {'Moles of gas': sf(1.2 / VM, 3, 'mol'), 'Mass of gas': sf(1.2 / VM * 44, 3, 'g')})
case(O, 'Atom Economy', 'Mr of desired=CaO; Product in=1; Mr of other product 1=CO2; 1 in=1', {'Atom economy': sf(100 * M(Ca=1, O=1) / M(Ca=1, C=1, O=3), 3, '%')}, work=['sum of Mr of all products'], miss='Mr of desired=CaO; Product in=1; Mr of other product 1=CO2')
case(E, 'Atom Economy', 'Mr of desired=Fe; Product in=2; Mr of other product 1=CO2; 1 in=3', {'Atom economy': sf(100 * 111.6 / (111.6 + 132), 3, '%')}, zero='Product in')
case(E, 'Atom Economy', 'Mr of desired=C2H5Br; Product in=1', {'Atom economy': '100 %'}, work=['No other product'], bad='Mr of desired=-5; Product in=1')
case(O, 'Atom Economy', 'Mr of desired=TiCl4; Product in=1; Mr of other product 1=CO; 1 in=2', {'Atom economy': sf(100 * (47.9 + 142) / (47.9 + 142 + 56), 3, '%')})
case(B, 'Atom Economy', 'Mr of desired=N2H4; Product in=1; Mr of other product 1=NaCl; 1 in=1; Mr of other product 2=H2O; 2 in=1', {'Atom economy': sf(100 * 32 / (32 + 58.5 + 18), 3, '%')})
T = lambda *t: [['', '', x] for x in t]
case(O, 'Mean Titre', '', {'Mean titre': sf((24.10 + 24.32) / 2, -2, 'cm3')}, table=T('24.10', '24.32', '24.80'), work=['the two closest', '0.22'], miss=T('24.10'), bad=T('24.10', '24.35', '24.60'))
case(O, 'Mean Titre', '', {'Mean titre': sf((19.60 + 19.40) / 2, -2, 'cm3')}, table=[['20.10', '0.50', ''], ['40.05', '20.10', ''], ['19.40', '0.00', '']], work=['the two closest'])
case(O, 'Mean Titre', '', {'Mean titre': sf((25.40 + 25.60) / 2, -2, 'cm3')}, table=T('26.30', '25.40', '25.60', '25.95'))
case(O, 'Mean Titre', '', {'Mean titre': sf((22.45 + 22.50) / 2 + 1e-9, -2, 'cm3')}, table=T('22.90', '22.45', '22.50'), work=['Concordant titres'])
case(O, 'Mean Titre', '', {'Mean titre': sf((18.85 + 18.99) / 2, -2, 'cm3')}, table=T('18.85', '18.99'))
case(E, 'Mean Titre', '', {'Mean titre': sf((24.10 + 24.20) / 2, -2, 'cm3')}, table=T('24.10', '24.20', '24.80'), bad=T('24.10', '24.32', '24.80'))
u = 'Uncertainty each=0.5; Number=2; Value measured=6.5; '
case(E, '% Uncertainty', 'Result=52.3; Accepted=57.1', {'Percentage error': sf(100 * 4.8 / 57.1, 3, '%')}, zero='Accepted', miss='Accepted=57.1')
case(O, '% Uncertainty', u + 'Result=52.3; Accepted=57.1', {'Percentage error': sf(100 * 4.8 / 57.1, 2, '%'), 'Percentage uncertainty': sf(100 / 6.5, 2, '%')}, work=['within the uncertainty'], bad='Result=52.3; Accepted=-57.1')
case(O, '% Uncertainty', u + 'Result=40.0; Accepted=57.1', {'Percentage error': sf(100 * 17.1 / 57.1, 2, '%')}, work=['more than the uncertainty'])
case(E, '% Uncertainty', 'Value measured=337; Accepted=334', {'Percentage error': sf(100 * 3 / 334, 3, '%')})
case(B, '% Uncertainty', 'Uncertainty each=0.05; Number=2; Value measured=24.60; 2nd one=0.06; 2nd value=25.0; Result=0.1023; Accepted=0.1000', {'Percentage error': sf(2.3, 2, '%'), 'Total % uncertainty': sf(10 / 24.6 + 6 / 25, 2, '%')}, work=['more than the uncertainty'])
case(E, 'Molecular Formula', 'Empirical=CH2O; Mr=180', {'Molecular formula': 'C6H12O6'}, miss='Mr=180')
case(O, 'Molecular Formula', 'Empirical=C2H5; Mr=58.0', {'Molecular formula': 'C4H10'}, bad='Empirical=C2H5; Mr=70')

#--- Atoms: sub-shells by the building-up order 1s 2s 2p 3s 3p 4s 3d 4p; Cr and Cu 4s1; ions lose 4s first ------------------
case(O, 'Protons and Electrons', 'or symbol=Fe^3+; Mass number=56', {'Protons': '26', 'Neutrons': '30', 'Electrons': '23', 'Configuration': '1s2 2s2 2p6 3s2 3p6 3d5'}, work=['before 3d'], miss='Mass number=56')
case(E, 'Protons and Electrons', 'Atomic=24', {'Configuration': '1s2 2s2 2p6 3s2 3p6 3d5 4s1'}, bad='or symbol=H^2+')
case(E, 'Protons and Electrons', 'or symbol=Cu', {'Protons': '29', 'Configuration': '1s2 2s2 2p6 3s2 3p6 3d10 4s1'}, bad='or symbol=Cu; Atomic=29')
case(O, 'Protons and Electrons', 'or symbol=Cu^2+', {'Electrons': '27', 'Configuration': '1s2 2s2 2p6 3s2 3p6 3d9'})
case(O, 'Protons and Electrons', 'Atomic=35; Charge=-1', {'Electrons': '36', 'Configuration': '1s2 2s2 2p6 3s2 3p6 3d10 4s2 4p6'}, zero='Atomic')
case(B, 'Protons and Electrons', 'or symbol=NH4^+', {'Protons': '11', 'Electrons': '10'}, work=['7+1x4=11'])
case(B, 'Protons and Electrons', 'or symbol=SO4^2-; Mass number=96', {'Protons': '48', 'Neutrons': '48', 'Electrons': '50'}, work=['total of all the atoms'])
case(E, 'Protons and Electrons', 'or symbol=Ga^3+', {'Electrons': '28', 'Configuration': '1s2 2s2 2p6 3s2 3p6 3d10'})
case(O, 'Protons and Electrons', 'or symbol=P', {'Configuration': '1s2 2s2 2p6 3s2 3p3'})
case(E, 'Protons and Electrons', 'or symbol=Ag', {'Protons': '47', 'Electrons': '47'}, work=['up to krypton'])

#--- Energetics --------------------------------------------------------------------------------------------------------------
q = .05 * SHC * 6.2
case(E, 'Calorimetry Q=mc\u0394T'.replace('\u0394', 'D'), 'Mass heated=50.0; Change=6.2; Moles that=0.0250', {'Heat gained': sf(q, 2, 'kJ'), 'Enthalpy change': sf(-q / .025, 2, 'kJ mol-1')}, work=['Q='], zero='Moles that')
case(O, 'Hess: Any Cycle', '', {'DH of the reaction': '-74.8 kJ mol-1'}, table=[[R, '1', '-393.5'], [R, '2', '-285.8'], [P, '1', '-890.3']], miss=[[R, '1', ''], [R, '2', '-285.8'], [P, '1', '-890.3']])
case(E, 'Hess: Any Cycle', 'DH of the reaction=-74.8', {'Its enthalpy change': sf((-74.8 + 393.5 - 890.3) / 2, 4, 'kJ mol-1')}, table=[[R, '1', '-393.5'], [R, '2', ''], [P, '1', '-890.3']], bad=[[R, '1', '-393.5'], [R, '2', ''], [P, '1', '']])
case(E, 'Hess: Any Cycle', '', {'DH of the reaction': '178.4 kJ mol-1'}, table=[[R, '1', '-17.6'], [P, '1', '-196.0']], zero=[[R, '0', '-17.6'], [P, '1', '-196.0']])
case(O, 'Hess: Any Cycle', 'DH of the reaction=-114.0', {'Its enthalpy change': sf((-55.5 * 2 + 45.0 + 114.0) / 2, 2, 'kJ mol-1')}, table=[[R, '2', '-55.5'], [R, '1', '45.0'], [P, '2', '']])
case(B, 'Hess: Any Cycle', '', {'DH of the reaction': '-847.6 kJ mol-1'}, table=[[R, '2', '-834.9'], [P, '1', '-822.2']])
S = [[R, '1', '186.2'], [R, '2', '205.0'], [P, '1', '213.6'], [P, '2', '69.9']]
case(E, 'Entropy Change', '', {'DSsystem': '-242.8 J K-1 mol-1'}, table=S, work=['DSsystem=sum S'], miss=S[:1] + [[P, '1', '']] + [[P, '2', '']])
case(E, 'Gibbs Free Energy', 'Enthalpy=178; Entropy=161; Temp=298 K', {'Gibbs change DG': sf(178 - 298 * .161, 3, 'kJ mol-1')}, work=['TxDSsystem', 'is positive: not feasible'], miss='Enthalpy=178; Temp=298 K')
case(O, 'Gibbs Free Energy', 'Find=T; Enthalpy=178; Entropy=161', {'Temperature': sf(178 / .161, 3, 'K')}, work=['Feasible above'], bad='Find=T; Enthalpy=178; Entropy=-161')
case(O, 'Gibbs Free Energy', 'Enthalpy=-92.0; Entropy=-199; Temp=298 K', {'Free energy change DG': sf(-92 + 298 * .199, 3, 'kJ mol-1')}, work=['is negative: feasible'])
G = [[R, '1', '-1206.9', '92.9'], [P, '1', '-635.1', '39.7'], [P, '1', '-393.5', '213.6']]
case(E, 'Gibbs from a Table', 'Temp=298 K', {'DG': sf(178.3 - .298 * 160.4, 4, 'kJ mol-1'), 'DH': '178.3 kJ mol-1', 'DSsystem': '160.4 J K-1 mol-1'}, table=G, work=['DH-TDSsystem'], miss=G[:1] + [[P, '1', '-635.1', '']])
case(O, 'Gibbs from a Table', 'Temp=1200 K', {'DG': sf(178.3 - 1.2 * 160.4, 3, 'kJ mol-1'), 'DS': '160.4 J K-1 mol-1'}, table=G, work=['is negative: feasible'], bad='or DH=100; Temp=1200 K')
g = (40 - 118) / 500.
case(E, 'DG Against T Graph', 'T at point 1=300 K; DG at point 1=118; T at point 2=800 K; DG at point 2=40.0', {'DH (the intercept)': sf(118 - 300 * g, 3, 'kJ mol-1'), 'DSsystem (-gradient)': sf(-g * 1000, 3, 'J K-1 mol-1')}, miss='T at point 1=300 K; DG at point 1=118')
case(E, 'Born-Haber Cycle', 'DH of form=-411; Atomisation of metal=107; 1st ion=496; Metal ions=1; Atomisation non=122; 1st el=-349; Non-metal=1', {'Lattice energy': sf(-411 - 107 - 496 - 122 + 349, 3, 'kJ mol-1')}, bad='DH of form=-411; Atomisation of metal=107; 1st ion=496; Metal ions=1; Atomisation non=122; Non-metal=1; Lattice energy=787')
case(O, 'Born-Haber Cycle', 'Lattice enthalpy=-2526; Atomisation of metal=148; 1st ion=738; 2nd ion=1451; Metal ions=1; Atomisation non=122; 1st el=-349; Non-metal=2', {'DH of formation': sf(148 + 738 + 1451 + 2 * (122 - 349) - 2526, 3, 'kJ mol-1')}, miss='Lattice enthalpy=-2526; Atomisation of metal=148')
h = 'Hydration, +=-406; + ions=1; Hydration, -=-364; - ions=1'
case(O, 'Enthalpy of Solution', 'Lattice enthalpy=-787; ' + h, {'DH of solution': sf(787 - 406 - 364, 2, 'kJ mol-1')}, work=['DLEH'], bad='Lattice enthalpy=787; ' + h)
case(E, 'Enthalpy of Solution', 'DH of sol=4; ' + h, {'Lattice energy': sf(-406 - 364 - 4, 3, 'kJ mol-1')}, miss='DH of sol=4')

#--- Kinetics --------------------------------------------------------------------------------------------------------------------
r = 'Rate=2.40e-4; Concentration of A=0.100; Order for A=2; Concentration of B=0.200; Order for B=1'
case(O, 'Rate Equation', r, {'Rate constant k': sf(2.4e-4 / .002, 3, 'dm6 mol-2 s-1')}, zero='Rate')
case(E, 'Rate Equation', 'Rate=2.40e-4; Concentration of A=0.100; Concentration of B=0.200; Order for B=1', {'Rate constant k': sf(2.4e-4 / .02, 3, 'dm3 mol-1 s-1')}, miss='Rate=2.40e-4; Order for B=1')
case(B, 'Rate Equation', 'Rate=2.40e-4; Order for A=0', {'Rate constant k': sf(2.4e-4, 3, 'mol dm-3 s-1')})
case(B, 'Rate Equation', 'Rate=2.40e-4; Concentration of A=0.100', {'Rate constant k': sf(2.4e-3, 3, 's-1')})
case(B, 'Rate Equation', 'Rate constant=0.0450; Concentration of A=0.200; Order for A=2; Concentration of B=0.300; Order for B=1', {'Rate': sf(.045 * .04 * .3, 3, 'mol dm-3 s-1')})
o = [['0.10', '0.10', '', '2.0e-4'], ['0.20', '0.10', '', '4.0e-4'], ['0.10', '0.20', '', '8.0e-4']]
case(B, 'Orders from Rates', '', {'Order for A': '1', 'Order for B': '2', 'Rate constant k': sf(2e-4 / .001, 2, 'dm6 mol-2 s-1')}, table=o, miss=o[:1])
k = 2.5e13 * exp(-95000 / 8.314 / 310)
case(O, 'Arrhenius Equation', 'Pre-exp=2.50e13 s-1; Activation=95.0; Temp=310 K', {'Rate constant k': sf(k, 3, 's-1')}, zero='Temp')
case(O, 'Arrhenius Equation', 'Rate constant=1.20e-3 s-1; Activation=80.0; Temp=300 K', {'Pre-exponential factor': sf(1.2e-3 * exp(80000 / 8.314 / 300), 3, 's-1')}, miss='Activation=80.0; Temp=300 K')
case(O, 'Arrhenius Equation', 'Rate constant=1.20e-3 s-1; Pre-exp=5.00e10 s-1; Temp=300 K', {'Activation energy Ea': sf(-8.314 * 300 * log(1.2e-3 / 5e10) / 1000, 3, 'kJ mol-1')}, bad='Rate constant=-1.20e-3 s-1; Pre-exp=5.00e10 s-1; Temp=300 K')
case(O, 'Arrhenius: Two k', 'k at temperature 1=1.50e-3; Temperature 1=300 K; k at temperature 2=6.00e-3; Temperature 2=320 K', {'Activation energy Ea': sf(8.314 * log(4) / (1 / 300 - 1 / 320) / 1000, 3, 'kJ mol-1')}, zero='Temperature 1')
case(O, 'ln k Graph: Gradient', 'Gradient (=-12500; Intercept=29.5', {'Activation energy Ea': sf(12500 * 8.314 / 1000, 3, 'kJ mol-1'), 'Pre-exponential factor': sf(exp(29.5), 3, 's-1')}, bad='Gradient (=12500')
case(E, 'Arrhenius Equation', 'Rate constant=0.0125 dm3 mol-1 s-1; Arrhenius=4.00e9 dm3 mol-1 s-1; Temp=320 K', {'Activation energy Ea': sf(-8.31 * 320 * log(.0125 / 4e9) / 1000, 3, 'kJ mol-1')}, zero='Temp')
case(E, 'ln k Graph: Gradient', 'The graph is=Use two; 1/T at point 1=0.00300; ln k at point 1=-2.10; 1/T at point 2=0.00340; ln k at point 2=-7.30', {'Activation energy Ea': sf(5.2 / 4e-4 * 8.31 / 1000, 3, 'kJ mol-1'), 'Intercept (ln A)': sf(-2.1 + 13000 * .003, 3)}, miss='The graph is=Use two; 1/T at point 1=0.00300; ln k at point 1=-2.10')
def fit(pts):                                   # least squares, from the definition
    n, sx, sy = len(pts), sum(x for x, _ in pts) / len(pts), sum(y for _, y in pts) / len(pts)
    m = sum((x - sx) * (y - sy) for x, y in pts) / sum((x - sx) ** 2 for x, _ in pts)
    return m, sy - m * sx
t = [(20, 120), (30, 62), (40, 33.5), (50, 18.9)]
m, _ = fit([(1 / (a + 273), -log(b)) for a, b in t])
TB = [[str(a), str(b)] for a, b in t]
case(E, 'ln k Graph: Data', 'Second=time; Temperatures in=\u00b0C', {'Activation energy Ea': sf(-m * 8.31 / 1000, 3, 'kJ mol-1'), 'Gradient': sf(m, 3, 'K')}, table=TB, work=['ln(1/t)', '20+273=293'], miss=TB[:1], bad=[['-300', '5'], ['20', '6']])
case(O, 'ln k Graph: Data', 'Second=time; Temperatures in=\u00b0C', {'Activation energy Ea': sf(-m * 8.314 / 1000, 3, 'kJ mol-1')}, table=TB)
m, _ = fit([(1 / a, log(b)) for a, b in ((298, 1.1e-4), (308, 2.3e-4), (318, 4.6e-4))])
case(O, 'ln k Graph: Data', 'Second=rate', {'Activation energy Ea': sf(-m * 8.314 / 1000, 3, 'kJ mol-1')}, table=[['298', '1.1e-4'], ['308', '2.3e-4'], ['318', '4.6e-4']], work=['ln(rate)', "A can't be found"], zero=[['298', '0'], ['308', '2.3e-4']])
case(E, 'ln k Graph: Data', 'Second=rate', {'Activation energy Ea': sf(-m * 8.31 / 1000, 3, 'kJ mol-1')}, table=[['298', '1.1e-4'], ['308', '2.3e-4'], ['318', '4.6e-4']], bad=[['298', '4.6e-4'], ['308', '2.3e-4']])
m, c = fit([(1 / a, b) for a, b in ((300, -8.10), (320, -6.35), (340, -4.80))])
case(B, 'ln k Graph: Data', 'Second=ln k', {'Gradient': sf(m, 3, 'K')}, table=[['300', '-8.10'], ['320', '-6.35'], ['340', '-4.80']])
g = 'Time at point 1=0; Value at point 1=0; Time at point 2=40; Value at point 2=26'
case(E, 'Rate from a Graph', 'What is=a vol; ' + g, {'Rate': sf(.65, 2, 'cm3 s-1')}, miss='What is=a vol; Time at point 1=0', unit='What is=a vol; Time at point 1=0 min; Value at point 1=0; Time at point 2=0.666667 min; Value at point 2=26')
case(O, 'Rate from a Graph', 'Time at point 1=0; Value at point 1=0.80; Time at point 2=40; Value at point 2=0.20', {'Gradient of tangent': '-0.015', 'Rate': sf(.6 / 40, 2, 'mol dm-3 s-1')}, bad='Time at point 1=40; Value at point 1=0.80; Time at point 2=40; Value at point 2=0.20')
case(O, 'Rate from a Graph', 'What is=a mass; Time at point 1=0 min; Value at point 1=126.40; Time at point 2=2 min; Value at point 2=125.20; Rate= min-1'.replace('; Rate= min-1', ''), {'Rate': sf(1.2 / 120, 2, 'g s-1')})
case(B, 'Rate from a Graph', 'What is=something; Time at point 1=10; Value at point 1=5.0; Time at point 2=30; Value at point 2=9.0', {'Rate': sf(.2, 2, 's-1')}, work=["the value's, per second"])

#--- Equilibria ----------------------------------------------------------------------------------------------------------------------
K3 = [['1', '', '0.400'], ['3', '', '0.300'], ['2', '', '0.240'], ['', '', ''], ['', '', '']]
kc = .12 ** 2 / (.2 * .15 ** 3)
case(O, 'Kc', 'Volume=2.00', {'Kc': sf(kc, 3, 'dm6 mol-2')}, table=K3, miss=K3[:1] + K3[3:] * 2)
case(E, 'Kc', 'Volume=2.00', {'Kc': sf(.1 / (.05 * .1), 2, 'dm3 mol-1')}, table=[['1', '', '0.10'], ['1', '', '0.20'], ['1', '', '0.20'], ['', '', ''], ['', '', '']], zero=[['1', '', '0'], ['1', '', '0.20'], ['1', '', '0.20'], ['', '', ''], ['', '', '']])
f = [.4 / .94 * 5, .3 / .94 * 5, .24 / .94 * 5]
case(E, 'Kp', 'Total pressure=5.00', {'Partial pressure of A': sf(f[0], 3, 'atm'), 'Kp': sf(f[2] ** 2 / f[0] / f[1] ** 3, 3, 'atm-2')}, table=K3, work=['p(A)'], miss=K3[:1] + K3[3:] * 2)
f = [x * 40 for x in f]
case(O, 'Kp', 'Total pressure=200', {'Partial pressure of B': sf(f[1], 3, 'kPa'), 'Kp': sf(f[2] ** 2 / f[0] / f[1] ** 3, 3, 'kPa-2')}, table=K3, work=['p(B)'], zero=[['1', '', '0']] + K3[1:])
case(E, 'Kp', 'The table=partial; Kp=0.0200', {'Partial pressure of C': sf(sqrt(.02 * .4 * .3 ** 3), 3, 'atm')}, table=K3[:2] + [['2', '', '']] + K3[3:])
case(E, 'K of Another Equation', 'K given=0.020; Its unit=atm; to the power=-2; The new=reversed; with its=1', {'New K': '50 atm2'}, zero='with its')
case(O, 'K of Another Equation', 'K given=0.020; Its unit=mol; to the power=1; The new=reversed; with its=1', {'New K': '50 dm3 mol-1'}, miss='Its unit=mol')
case(E, 'K of Another Equation', 'K given=6.25; Its unit=atm; to the power=-1; The new=the same; with its=2', {'New K': '39.1 atm-2'})
case(O, 'K of Another Equation', 'K given=6.25; Its unit=mol; to the power=-2; The new=the same; with its=0.5', {'New K': '2.50 dm3 mol-1'})
case(B, 'K of Another Equation', 'K given=8.0; Its unit=kPa; to the power=-2; The new=reversed; with its=0.5', {'New K': sf(8 ** -.5, 2, 'kPa')})

#--- Acids and bases -------------------------------------------------------------------------------------------------------------------
KW = 10 ** -13.26
case(E, 'pH and [H+]', 'pKw=13.26; [OH-]=0.100', {'pH': sf(-log10(KW / .1), -2), '[H+]': sf(KW / .1, 3, 'mol dm-3')}, bad='pKw=13.26; Kw=5.5e-14; [OH-]=0.100')
case(E, 'pH and [H+]', 'Kw=5.48e-14', {'pKw': sf(-log10(5.48e-14), -2)}, miss='')
case(E, 'pH and [H+]', 'pKw=14.00; pH=11.40', {'[OH-]': sf(1e-14 / 10 ** -11.4, 4, 'mol dm-3')}, zero='[OH-]=0')
case(E, 'pH of a Strong Base', 'Concentration=0.100; pKw=13.26', {'pH': sf(-log10(KW / .1), -2)}, zero='Concentration')
case(E, 'pH of a Strong Base', 'Concentration=0.0500; OH-=2; pKw=14.17', {'pH': sf(14.17 + log10(.1), -2)}, miss='pKw=14.17')
case(E, 'Kw of Pure Water', 'pH=6.63', {'Kw': sf(10 ** -13.26, 3, 'mol2 dm-6'), 'pKw': '13.26'}, miss='')
case(E, 'Kw of Pure Water', 'pKw=13.02', {'pH': '6.51', 'Kw': sf(10 ** -13.02, 3, 'mol2 dm-6')})
def ha(K, c): return (-K + sqrt(K * K + 4 * K * c)) / 2          # without the approximation: x2 + K x - K c = 0
def weak(b, K, c, s, n, **more):
    x, y = sqrt(K * c), ha(K, c)
    w = [sf(-log10(y), -2), '%s %%' % sf(100 * y / c, 2)] if sf(-log10(x), -2) != sf(-log10(y), -2) else []
    case(b, 'Weak Acid: Ka, pH', s, {'pH': sf(-log10(x), -2), '[H+]': sf(x, n, 'mol dm-3')}, work=w, **more)
weak(O, 6.3e-3, .1, 'Ka=6.3e-3; Concentration=0.100', 2, zero='Ka')
weak(E, 1.74e-5, .1, 'Ka=1.74e-5; Concentration=0.100', 3, miss='Concentration=0.100')
weak(E, 10 ** -3.17, .0500, 'pKa=3.17; Concentration=0.0500', 3, bad='pKa=3.17; Concentration=-0.0500')
weak(O, 1.3e-5, 2.0, 'Ka=1.3e-5; Concentration=2.0', 2)
weak(B, 4.0e-2, .2, 'Ka=0.040; Concentration=0.20', 2)
H = 10 ** -1.6
case(O, 'Weak Acid: Ka, pH', 'pH=1.60; Concentration=0.100', {'Ka': sf(H * H / .1, 3, 'mol dm-3'), 'pKa': sf(-log10(H * H / .1), -2)}, work=[sf(H * H / (.1 - H), 3), '25 %'], bad='pH=0.50; Concentration=0.100')
H = 10 ** -2.88
case(E, 'Weak Acid: Ka, pH', 'pH=2.88; Ka=1.74e-5', {'Concentration [HA]': sf(H * H / 1.74e-5, 3, 'mol dm-3')})
r = 1.74e-5 / 1e-5
case(O, 'Buffer', 'Ka=1.74e-5; pH=5.00', {'[A-]/[HA]': sf(r, 3)}, miss='Total volume=500 cm3')
case(E, 'Buffer', 'pKa=4.76; pH=4.30', {'[A-]/[HA]': sf(10 ** (4.30 - 4.76), 3)})
case(O, 'Buffer', 'Ka=1.74e-5; pH=5.00; Total volume=500 cm3', {'Volume of acid': sf(500 / (1 + r), 3, 'cm3'), 'Volume of salt solution': sf(500 * r / (1 + r), 3, 'cm3')}, work=['the same concentration'], bad='Ka=1.74e-5; pH=5.00; Total volume=500 cm3; Conc. of salt=0.50')
v = 500 / (1 + r * .2 / .5)                     # V(acid) + V(salt) = 500, c V the moles
case(E, 'Buffer', 'Ka=1.74e-5; pH=5.00; Total volume=500 cm3; Conc. of weak=0.200; Conc. of salt=0.500', {'Volume of acid': sf(v, 3, 'cm3'), 'Volume of salt solution': sf(500 - v, 3, 'cm3')}, zero='Total volume')
case(B, 'Buffer', 'Ka=1.74e-5; pH=5.00; Conc. of weak=0.200', {'Conc. of salt': sf(.2 * r, 3, 'mol dm-3')})
def titr(w, a, v, b, K=None):                   # the pH by the charge balance: [H+] + [Na+] = [OH-] + [A-]
    lo, hi = 0., 14.
    for _ in range(80):
        p = (lo + hi) / 2
        h, V = 10 ** -p, v + w
        q = h + b * w / V - 1e-14 / h - a * v / V * (K / (K + h) if K else 1)
        lo, hi = (p, hi) if q > 0 else (lo, p)
    return p
def steep(*a): return 'pH %.1f to %.1f' % (titr(a[1] * a[0] / a[2] * .98, *a), titr(a[1] * a[0] / a[2] * 1.02, *a))
c = 'Conc. of acid=0.100; Volume of acid=25.0 cm3; Conc. of base=0.100'
case(E, 'Titration Curve', 'Acid in=Weak; Ka=1.74e-5; ' + c, {'Volume at equivalence': '25.0 cm3', 'pH at half-equivalence': '4.76'}, work=[steep(.1, 25, .1, 1.74e-5), 'phenol red, phenolphthalein'], miss='Acid in=Weak; ' + c)
case(O, 'Titration Curve', 'Acid in=Weak; Ka=1.74e-5; ' + c + '; Indicator=3.2; to pH=4.4', {'The indicator': "doesn't suit"}, bad=c + '; Indicator=8.2')
case(O, 'Titration Curve', c + '; Indicator=8.2; to pH=10.0', {'The indicator': 'suits'}, work=[steep(.1, 25, .1)], zero='Conc. of base')
case(E, 'Titration Curve', c + '; Indicator=1.2; to pH=2.8', {'The indicator': "doesn't suit"})
case(O, 'Titration Curve', 'Base in=Weak; ' + c, {'pH at the start': '1.00'}, work=['Methyl orange suits, phenolphthalein doesn'])
case(B, 'Titration Curve', 'Acid in=Weak; Ka=1.74e-5; Base in=Weak; ' + c + '; Indicator=6.0; to pH=7.6', {'The indicator': "doesn't suit"}, work=['no steep part'])

#--- Cells, oxidation numbers, analysis ---------------------------------------------------------------------------------------------------
case(E, 'Standard Emf', 'E of right=0.34; E of left=-0.76', {'Standard emf': '1.10 V'}, work=['E(cell)=E(right)-E(left)', 'DStotal is positive'], miss='E of right=0.34')
case(O, 'Cell Potential', 'E of +=0.34; E of -=-0.76', {'Standard cell potential': '1.10 V'}, work=['E(cell)=E(+)-E(-)'], miss='E of +=0.34')
case(O, 'Cell Potential', 'Standard cell=0.46; E of +=0.80', {'E of - electrode': '0.34 V'}, bad='Standard cell=0.46; E of +=0.80; E of -=0.34')
hc = [['Zn^2+', 'Zn', '-0.76'], ['Cu^2+', 'Cu', '0.34']]
case(O, 'Cell from Half-Cells', '', {'Standard cell potential': '1.10 V', 'Oxidised, at the -': 'Zn', 'Reduced, at the +': 'Cu2+'}, table=hc, work=['Overall: Cu2+ + Zn -> Cu + Zn2+'], miss=hc[:1])
case(E, 'Cell from Half-Cells', '', {'Standard emf': '1.10 V'}, table=hc, work=['Cell diagram: Zn(s)|Zn2+(aq)||Cu2+(aq)|Cu(s)'], miss=hc[:1])
case(O, 'Oxidation Number', 'Formula=SO3', {'Oxidation number of S': '+6', 'Oxidation number of O': '-2'}, work=['the charge, 0'], miss='')
case(E, 'Oxidation Number', 'Formula=Cr2O7^2-', {'Oxidation number of Cr': '+6'})
case(B, 'Oxidation Number', 'Formula=Cr(NH3)6^3+', {'Oxidation number of Cr': '+3'})
case(O, 'Calibration Curve', 'Conc. at point 1=0; Reading at point 1=0; Conc. at point 2=0.500; Reading at point 2=42.0; Reading, sample=30.0', {'Conc. of the sample': sf(30 / 84., 3, 'mol dm-3')}, bad='Conc. at point 1=0; Reading at point 1=5; Conc. at point 2=0.500; Reading at point 2=5; Reading, sample=30.0')
#--- (the new tools' cases go above this line)

def key(c): return c[0], c[1], str(c[3].get('table')), str(c[3]['board'])
if __name__ == '__main__':
    lines = [' (%r, %r, %r, dict(%s)),' % (f, v, w, ', '.join('%s=%r' % x for x in d.items() if x[1] != [])) for f, v, w, d in W]
    if '-w' in sys.argv: print('\n'.join(lines)); sys.exit()
    from sci_chem_cases import CASES
    have = {key(c): c for c in CASES if 'board' in c[3]}
    mine = {key(c): c for c in W}
    bad = [k for k in have if k not in mine] + [k for k in mine if k not in have or have[k][2] != mine[k][2]]
    for k in bad: print('NOT THE SAME:', k, 'cases:', have.get(k, ['', '', None])[2], 'worked out:', mine.get(k, ['', '', None])[2])
    print('passed %d of %d' % (len(set(have) | set(mine)) - len(set(bad)), len(set(have) | set(mine))))
