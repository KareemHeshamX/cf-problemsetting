
import java.io.*;
import java.math.BigInteger;
import java.util.*;

public class Main {

    // Three distinct primes > 1e9
    static final long P1 = 1150439839L;
    static final long P2 = 1450873751L;
    static final long P3 = 1464507013L;

    // modular inverse of 2 under each prime (p is odd => inv2 = (p+1)/2)
    static final long INV2_P1 = (P1 + 1) / 2;
    static final long INV2_P2 = (P2 + 1) / 2;
    static final long INV2_P3 = (P3 + 1) / 2;

    // BigInteger versions of primes for fast modular reduction of large strings
    static final BigInteger BP1 = BigInteger.valueOf(P1);
    static final BigInteger BP2 = BigInteger.valueOf(P2);
    static final BigInteger BP3 = BigInteger.valueOf(P3);

    // Global shift state
    static long ip1 = 1, ip2 = 1, ip3 = 1;

    /** Parse big decimal string s and return s mod p using BigInteger. */
    static long modStr(String s, BigInteger p) {
        // BigInteger.valueOf + string constructor is fastest for this problem's sizes
        return new BigInteger(s).mod(p).longValue();
    }

    /** Build the 3-element long[] key from a long value (type-1 insert). */
    static long[] keyFromLong(long x) {
        return new long[]{
            x % P1 * ip1 % P1,
            x % P2 * ip2 % P2,
            x % P3 * ip3 % P3
        };
    }

    /** Build the 3-element long[] key from a decimal string (type-2/3 query). */
    static long[] keyFromStr(String s) {
        long v1 = modStr(s, BP1);
        long v2 = modStr(s, BP2);
        long v3 = modStr(s, BP3);
        return new long[]{
            v1 * ip1 % P1,
            v2 * ip2 % P2,
            v3 * ip3 % P3
        };
    }

    // Pack a 3-long key into a single long[] and use a helper map with Long[] keys.
    // We encode as a single long by bit-packing is tricky (each <2^31), so we use
    // a Map<String, Integer> keyed by "a,b,c" ? simple and safe for this problem.
    static String encodeKey(long[] k) {
        return k[0] + "," + k[1] + "," + k[2];
    }

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        PrintWriter out = new PrintWriter(new BufferedWriter(new OutputStreamWriter(System.out)));

        int q = Integer.parseInt(br.readLine().trim());
        HashMap<String, Integer> cnt = new HashMap<>(1 << 17, 0.25f);

        for (int i = 0; i < q; i++) {
            StringTokenizer st = new StringTokenizer(br.readLine());
            int t = Integer.parseInt(st.nextToken());

            if (t == 1) {
                long x = Long.parseLong(st.nextToken());
                String key = encodeKey(keyFromLong(x));
                cnt.merge(key, 1, Integer::sum);

            } else if (t == 2) {
                String s = st.nextToken();
                String key = encodeKey(keyFromStr(s));
                Integer v = cnt.get(key);
                if (v != null) {
                    if (v == 1) cnt.remove(key);
                    else cnt.put(key, v - 1);
                }

            } else if (t == 3) {
                String s = st.nextToken();
                String key = encodeKey(keyFromStr(s));
                Integer v = cnt.get(key);
                out.println(v != null && v > 0 ? "YES" : "NO");

            } else { // t == 4
                ip1 = ip1 * INV2_P1 % P1;
                ip2 = ip2 * INV2_P2 % P2;
                ip3 = ip3 * INV2_P3 % P3;
            }
        }

        out.flush();
    }
}
