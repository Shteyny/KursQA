import org.junit.Test;
import static org.junit.Assert.*;

public class MatrixTest {
    private final Matrix a = new Matrix(new double[][]{{1, 2, 3}, {4, 5, 6}});

    private static void check(double[][] expected, Matrix actual) {
        assertEquals(expected.length, actual.rows());
        assertEquals(expected[0].length, actual.columns());
        for (int i = 0; i < expected.length; i++) {
            for (int j = 0; j < expected[i].length; j++) {
                assertEquals(expected[i][j], actual.get(i, j), 1e-10);
            }
        }
    }

    @Test public void constructionAndElementAccess() {
        Matrix zero = new Matrix(2, 1);
        check(new double[][]{{0}, {0}}, zero);
        zero.set(1, 0, -2.5);
        assertEquals(-2.5, zero.get(1, 0), 0);
        double[][] values = {{3}};
        Matrix copy = new Matrix(values);
        values[0][0] = 0;
        assertEquals(3, copy.get(0, 0), 0);
    }

    @Test public void invalidConstruction() {
        assertThrows(IllegalArgumentException.class, () -> new Matrix(0, 1));
        assertThrows(IllegalArgumentException.class, () -> new Matrix(2, -1));
        assertThrows(IllegalArgumentException.class, () -> new Matrix(new double[][]{{1}, {}}));
    }

    @Test public void comparisonTolerance() {
        Matrix zero = new Matrix(1, 1);
        Matrix value = new Matrix(new double[][]{{Matrix.EPS}});
        assertTrue(zero.approximatelyEquals(value));
        value.set(0, 0, Math.nextUp(Matrix.EPS));
        assertFalse(zero.approximatelyEquals(value));
        assertFalse(zero.approximatelyEquals(a));
        assertFalse(zero.approximatelyEquals(null));
    }

    @Test public void additionAndSubtraction() {
        Matrix b = new Matrix(new double[][]{{2, -1, 3}, {1, 0, 4}});
        check(new double[][]{{3, 1, 6}, {5, 5, 10}}, a.add(b));
        check(new double[][]{{-1, 3, 0}, {3, 5, 2}}, a.subtract(b));
    }

    @Test public void scalarMultiplication() {
        check(new double[][]{{-0.5, -1, -1.5}, {-2, -2.5, -3}}, a.multiply(-0.5));
        check(new double[][]{{0, 0, 0}, {0, 0, 0}}, a.multiply(0));
    }

    @Test public void transposeAndMatrixProduct() {
        Matrix t = a.transpose();
        check(new double[][]{{1, 4}, {2, 5}, {3, 6}}, t);
        check(new double[][]{{14, 32}, {32, 77}}, a.multiply(t));
    }

    @Test public void incompatibleDimensions() {
        assertThrows(IllegalArgumentException.class, () -> a.add(a.transpose()));
        assertThrows(IllegalArgumentException.class, () -> a.subtract(a.transpose()));
        assertThrows(IllegalArgumentException.class, () -> a.multiply(a));
        assertThrows(IllegalStateException.class, a::determinant);
        assertThrows(IllegalStateException.class, a::complements);
        assertThrows(IllegalStateException.class, a::inverse);
    }

    @Test public void singleElement() {
        Matrix single = new Matrix(new double[][]{{-4}});
        assertEquals(-4, single.determinant(), 0);
        check(new double[][]{{1}}, single.complements());
        check(new double[][]{{-0.25}}, single.inverse());
    }

    @Test public void twoByTwo() {
        Matrix m = new Matrix(new double[][]{{1, 2}, {3, 4}});
        assertEquals(-2, m.determinant(), 0);
        check(new double[][]{{4, -3}, {-2, 1}}, m.complements());
        check(new double[][]{{-2, 1}, {1.5, -0.5}}, m.inverse());
    }

    @Test public void threeByThree() {
        Matrix m = new Matrix(new double[][]{{1, 2, 3}, {0, 1, 4}, {5, 6, 0}});
        assertEquals(1, m.determinant(), 0);
        check(new double[][]{{-24, 18, 5}, {20, -15, -4}, {-5, 4, 1}}, m.inverse());
    }

    @Test public void inverseThreshold() {
        assertThrows(ArithmeticException.class, () -> new Matrix(2, 2).inverse());
        Matrix tiny = new Matrix(new double[][]{{-Matrix.EPS / 2}});
        assertThrows(ArithmeticException.class, tiny::inverse);
        tiny.set(0, 0, -Matrix.EPS);
        assertEquals(-1 / Matrix.EPS, tiny.inverse().get(0, 0), 0);
    }
}
