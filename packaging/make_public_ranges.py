import ipaddress
import json
from pathlib import Path

def complement(version, exceptions):
    remaining = [ipaddress.ip_network('0.0.0.0/0' if version == 4 else '::/0')]
    for exception in map(ipaddress.ip_network, exceptions):
        next_ranges = []
        for network in remaining:
            if exception.subnet_of(network): next_ranges.extend(network.address_exclude(exception))
            else: next_ranges.append(network)
        remaining = next_ranges
    return sorted(remaining, key=lambda x: int(x.network_address))

v4 = complement(4, ['10.0.0.0/8','127.0.0.0/8','172.16.0.0/12','192.168.0.0/16',
                    '224.0.0.251/32','239.255.255.250/32','255.255.255.255/32'])
v6 = complement(6, ['::1/128','fc00::/7','fe80::/10','ff02::/16'])
def blocked(address, ranges): return any(ipaddress.ip_address(address) in x for x in ranges)
for address in ['10.0.0.1','172.16.1.1','172.31.255.254','192.168.1.2','127.0.0.1',
                '224.0.0.251','239.255.255.250','255.255.255.255']:
    assert not blocked(address, v4), address
for address in ['1.1.1.1','8.8.8.8','172.15.255.255','172.32.0.1','192.169.0.1','169.254.169.254']:
    assert blocked(address, v4), address
for address in ['::1','fd00::1','fe80::1','ff02::fb']: assert not blocked(address, v6), address
assert blocked('2001:4860:4860::8888', v6)
out = Path(__file__).resolve().parent/'public-address-ranges.json'
out.write_text(json.dumps({'ipv4':[str(x) for x in v4], 'ipv6':[str(x) for x in v6]}, indent=2)+'\n')
print('Verified firewall address boundaries:',len(v4),'IPv4 and',len(v6),'IPv6 ranges.')
