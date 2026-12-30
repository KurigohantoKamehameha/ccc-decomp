#!/usr/bin/env python3
"""Check the translated vector unit code against plain mathematics. Needs only a C compiler: python3 port/tools/test_vfpu.py"""
import ctypes
import glob
import math
import os
import random
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
F, P = ctypes.c_float, ctypes.c_void_p


def build(folder):
    out = []
    for src in sorted(glob.glob(os.path.join(ROOT, 'src/vfpu/*.c'))):
        name = os.path.basename(src)
        if name.startswith(('Crt_', '__', 'sceVfpuMem', 'sceWave')):
            continue
        dst = os.path.join(folder, name)
        subprocess.run([sys.executable, os.path.join(HERE, 'gen_vfpu.py'), src, dst], check=True)
        out.append(dst)
    state = os.path.join(folder, 'state.c')
    open(state, 'w').write('#include "vfpu.h"\nPORT_THREAD_LOCAL VfpuState g_Vfpu;\n')
    lib = os.path.join(folder, 'vfpu.so')
    compat = os.path.join(ROOT, 'port/compat')
    subprocess.run([os.environ.get('CC', 'cc'), '-shared', '-fPIC', '-O2', '-w', '-I' + compat, '-include',
                    os.path.join(compat, 'compat.h'), '-o', lib] + out + [state, '-lm'], check=True)
    return ctypes.CDLL(lib)


def main():
    folder = tempfile.mkdtemp()
    lib = build(folder)
    rnd = random.Random(1)
    failed, count = [], 0

    def call(name, *args, floats=None):
        """Call NAME(out, inputs...). Lists become float arrays; returns the 16 floats of out."""
        out = (F * 16)(*[99.0] * 16)
        real = [(F * len(a))(*a) if isinstance(a, list) else F(a) if isinstance(a, float) else a for a in args]
        fn = getattr(lib, name)
        fn.restype = P
        fn(out, *real)
        return list(out)

    def scalar(name, *args):
        fn = getattr(lib, name)
        fn.restype = F
        return fn(*[(F * len(a))(*a) if isinstance(a, list) else F(a) for a in args])

    def check(name, got, want, eps=2e-4):
        nonlocal count
        count += 1
        got, want = [got] if isinstance(got, float) else got, [want] if isinstance(want, float) else want
        if any(not abs(g - w) <= eps * max(1.0, abs(w)) for g, w in zip(got, want)):
            failed.append((name, [round(x, 4) for x in got[:len(want)]], [round(x, 4) for x in want]))

    def vec(n=4):
        return [rnd.uniform(-3, 3) for _ in range(n)]

    # Matrices are lists of 16 floats, one column after the other.
    def mul(a, b):
        return [sum(a[k * 4 + r] * b[c * 4 + k] for k in range(4)) for c in range(4) for r in range(4)]

    def apply(m, v):
        return [sum(m[k * 4 + r] * v[k] for k in range(4)) for r in range(4)]

    def cross(a, b):
        return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]

    def dot(a, b):
        return sum(x * y for x, y in zip(a, b))

    def norm(a):
        n = math.sqrt(dot(a, a))
        return [x / n for x in a]

    def turn(axis, angle):
        c, s = math.cos(angle), math.sin(angle)
        return {'x': [1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0, 0, 0, 0, 1], 'y': [c, 0, -s, 0, 0, 1, 0, 0, s, 0, c, 0, 0, 0, 0, 1],
                'z': [c, s, 0, 0, -s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1]}[axis]

    def det3(a, b, c):
        return dot(a, cross(b, c))

    def det4(m):
        total = 0.0
        for c in range(4):
            rest = [[m[k * 4 + r] for r in (1, 2, 3)] for k in range(4) if k != c]
            total += (-1) ** c * m[c * 4] * det3(*rest)
        return total

    identity = [float(i % 5 == 0) for i in range(16)]
    for _ in range(50):
        a, b, v, w = vec(16), vec(16), vec(), vec()
        t = rnd.uniform(0, 1)
        angle = rnd.uniform(-7, 7)
        check('Mat4Mul', call('Vfpu_Mat4Mul', a, b), mul(a, b))
        check('Mat4TransformVec4', call('Vfpu_Mat4TransformVec4', a, v), apply(a, v))
        check('Mat4Identity', call('Vfpu_Mat4Identity'), identity)
        check('Mat4Scale', call('Vfpu_Mat4Scale', a, t), [x * t for x in a])
        check('Mat4Translate', call('Vfpu_Mat4Translate', a, v), a[:12] + [a[12 + i] + v[i] for i in range(3)])
        check('Mat4Determinant', scalar('Vfpu_Mat4Determinant', a), det4(a), 1e-3)
        determinant = (F * 1)()
        inverse = call('sceVfpuMatrix4Inverse2', determinant, a)
        if abs(det4(a)) > 1:
            check('Matrix4Inverse2', mul(inverse, a), identity, 2e-3)
            check('Matrix4Inverse2 determinant', determinant[0], det4(a), 1e-3)
        for axis in 'xyz':
            check('Matrix4Rot' + axis, call('sceVfpuMatrix4Rot' + axis.upper(), a, angle), mul(turn(axis, angle), a), 1e-3)
        rigid = mul(turn('y', angle), turn('x', t))
        rigid[12:15] = v[:3]
        check('Mat4InverseRigid', mul(call('Vfpu_Mat4InverseRigid', rigid), rigid), identity, 1e-3)
        eye, target, up = vec(), vec(), [0.0, 1.0, 0.0, 0.0]
        look = call('Vfpu_Mat4LookAt', eye, target, up)
        away = norm([eye[i] - target[i] for i in range(3)])
        check('Mat4LookAt eye', apply(look, eye[:3] + [1.0]), [0.0, 0.0, 0.0, 1.0], 1e-3)
        check('Mat4LookAt direction', apply(look, away + [0.0])[:3], [0.0, 0.0, 1.0], 1e-3)
        for n in (3, 4):
            check('Vec%dNormalize' % n, call('Vfpu_Vec%dNormalize' % n, v), norm(v[:n]))
        check('Vec2Normalize', call('Vfpu_Vec2Normalize', v), norm(v[:2]))
        check('Vec3Cross', call('Vfpu_Vec3Cross', v, w), cross(v, w))
        check('Vec4Cross', call('Vfpu_Vec4Cross', v, w), cross(v, w) + [0.0])
        check('Vec3Dot', scalar('Vfpu_Vec3Dot', v, w), dot(v[:3], w[:3]))
        check('Vec3Lerp', call('Vfpu_Vec3Lerp', v, w, t), [x + (y - x) * t for x, y in zip(v[:3], w)])
        for name, f in (('Add', lambda x, y: x + y), ('Sub', lambda x, y: x - y), ('Mul', lambda x, y: x * y)):
            check('Vec3' + name, call('Vfpu_Vec3' + name, v, w), [f(x, y) for x, y in zip(v[:3], w)])
        p, q = norm(v), norm(w)
        product = [p[3] * q[i] + q[3] * p[i] + cross(p, q)[i] for i in range(3)] + [p[3] * q[3] - dot(p[:3], q[:3])]
        check('QuatMul', call('Vfpu_QuatMul', p, q), product)
        matrix = call('Vfpu_QuatToMat4', p)
        spun = cross(p, v)
        spun = [v[i] + 2 * (p[3] * spun[i] + cross(p, spun)[i]) for i in range(3)]
        check('QuatToMat4', apply(matrix, v[:3] + [1.0]), spun + [1.0], 1e-3)
        back = call('sceVfpuQuaternionFromMatrix', matrix)[:4]
        check('QuaternionFromMatrix', abs(dot(back, p)), 1.0, 1e-3)
        c = dot(p, q)
        half = math.acos(min(1.0, abs(c)))
        if half > 0.1:
            s = [(x * math.sin((1 - t) * half) + math.copysign(1, c) * y * math.sin(t * half)) / math.sin(half) for x, y in zip(p, q)]
            check('QuaternionSlerp', call('sceVfpuQuaternionSlerp', p, q, t), s, 2e-3)
        check('Sinf', scalar('Vfpu_Sinf', angle), math.sin(angle))
        check('Cosf', scalar('Vfpu_Cosf', angle), math.cos(angle))
        check('Sqrtf', scalar('Vfpu_Sqrtf', abs(angle)), math.sqrt(abs(angle)))
        check('ScalarAcos', scalar('sceVfpuScalarAcos', t * 2 - 1), math.acos(t * 2 - 1), 1e-3)
        check('ScalarAtan', scalar('sceVfpuScalarAtan', angle), math.atan(angle), 1e-3)
        check('ScalarAtan2', scalar('sceVfpuScalarAtan2', v[0], v[1]), math.atan2(v[0], v[1]), 1e-3)
    fov, aspect, near, far = 0.8, 480 / 272, 1.0, 1000.0
    cot = 1 / math.tan(fov / 2)
    perspective = [cot / aspect, 0, 0, 0, 0, cot, 0, 0, 0, 0, (near + far) / (near - far), -1, 0, 0, 2 * near * far / (near - far), 0]
    check('PerspectiveMatrix', call('sceVfpuPerspectiveMatrix', fov, aspect, near, far), perspective, 1e-3)
    ortho = [2 / 480, 0, 0, 0, 0, 2 / -272, 0, 0, 0, 0, -1, 0, -1, 1, 0, 1]
    check('OrthoMatrix', call('sceVfpuOrthoMatrix', 0.0, 480.0, 272.0, 0.0, -1.0, 1.0), [float(x) for x in ortho], 1e-3)

    for name, got, want in failed[:20]:
        print('WRONG %s\n  got  %s\n  want %s' % (name, got, want))
    print('%d checks, %d wrong: %s' % (count, len(failed), ', '.join(sorted({f[0] for f in failed})) or 'none'))
    sys.exit(bool(failed))


if __name__ == '__main__':
    main()
