"""Install a locally built emoji pack through the device's authenticated API."""
import argparse
import base64
import json
import struct
import urllib.request
import uuid
import zlib
from pathlib import Path


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base-url',required=True)
    parser.add_argument('--auth-file',required=True,type=Path)
    parser.add_argument('--pack',type=Path,default=Path('dist/emoji/emoji17.pack'))
    args=parser.parse_args()
    blob=args.pack.read_bytes()
    assert len(blob)>=32,'Truncated pack'
    magic,count,stride,length,crc,s1,s2=struct.unpack('<8s6I',blob[:32])
    assert magic==b'CYDEMO17' and stride==1740 and (s1,s2)==(16,18),'Unsupported pack'
    assert len(blob)==32+length and length==count*stride and zlib.crc32(blob[32:])==crc,'Pack checksum/length failure'
    auth=json.loads(args.auth_file.read_text(encoding='utf-8'))
    header={'Authorization':'Basic '+base64.b64encode((auth['username']+':'+auth['password']).encode()).decode()}
    http=urllib.request.build_opener(urllib.request.ProxyHandler({}))
    boundary='----CydEmoji'+uuid.uuid4().hex
    body=('--'+boundary+'\r\nContent-Disposition: form-data; name="file"; filename="emoji17.pack"\r\nContent-Type: application/octet-stream\r\n\r\n').encode()+blob+('\r\n--'+boundary+'--\r\n').encode()
    request=urllib.request.Request(args.base_url.rstrip('/')+'/assets/emoji',data=body,
        headers={**header,'Content-Type':'multipart/form-data; boundary='+boundary},method='POST')
    with http.open(request,timeout=180) as response:
        print(response.status,response.read().decode('utf-8'))
    with http.open(urllib.request.Request(args.base_url.rstrip('/')+'/assets/emoji/status',headers=header),timeout=15) as response:
        status=json.load(response)
    assert status.get('ready') and status.get('count')==count,'Asset activation not confirmed'
    print(json.dumps(status))


if __name__=='__main__':
    main()
