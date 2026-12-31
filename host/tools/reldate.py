#!/usr/bin/env python3
"""reldate.py: the time of everything on the floppies, the tape and the disks of a release and of the members of its libraries, in seconds (UTC): the date
of the release, src/RELEASE_DATE; SOURCE_DATE_EPOCH of the environment wins. reldate.py [touch]: prints it, touch: as touch -t takes it (TZ=UTC)."""
import datetime
import os
import sys


def seconds():
    if os.environ.get('SOURCE_DATE_EPOCH'):
        return int(os.environ['SOURCE_DATE_EPOCH'])
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'RELEASE_DATE')) as f:
        d = datetime.datetime.strptime(f.readline().strip(), '%m/%d/%y %H:%M:%S')
    return int(d.replace(tzinfo=datetime.timezone.utc).timestamp())


if __name__ == '__main__':
    t = seconds()
    print(datetime.datetime.fromtimestamp(t, datetime.timezone.utc).strftime('%Y%m%d%H%M.%S') if sys.argv[1:] == ['touch'] else t)
