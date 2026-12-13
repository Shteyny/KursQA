import java.util.Objects;
import java.util.function.DoubleBinaryOperator;

public final class Matrix {
    public static final double EPS = 1e-7;
    private final double[][] data;

    public Matrix(int rows, int columns) {
        if (rows < 1 || columns < 1) {
            throw new IllegalArgumentException("Matrix dimensions must be positive");
        }
        data = new double[rows][columns];
    }

    public Matrix(double[][] values) {
        if (values.length == 0 || values[0] == null || values[0].length == 0) {
            throw new IllegalArgumentException("Matrix must have at least one row and column");
        }
        data = new double[values.length][];
        for (int i = 0; i < values.length; i++) {
            if (values[i] == null || values[i].length != values[0].length) {
                throw new IllegalArgumentException("Rows must have equal length");
            }
            data[i] = values[i].clone();
        }
    }

    public int rows() {
        return data.length;
    }

    public int columns() {
        return data[0].length;
    }

    public double get(int row, int column) {
        return data[row][column];
    }

    public void set(int row, int column, double value) {
        data[row][column] = value;
    }

    public boolean approximatelyEquals(Matrix other) {
        if (other == null || rows() != other.rows() || columns() != other.columns()) {
            return false;
        }
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < columns(); j++) {
                if (Math.abs(data[i][j] - other.data[i][j]) > EPS) {
                    return false;
                }
            }
        }
        return true;
    }

    public Matrix add(Matrix other) {
        return combine(other, (a, b) -> a + b);
    }

    public Matrix subtract(Matrix other) {
        return combine(other, (a, b) -> a - b);
    }

    private Matrix combine(Matrix other, DoubleBinaryOperator operation) {
        Objects.requireNonNull(other);
        if (rows() != other.rows() || columns() != other.columns()) {
            throw new IllegalArgumentException("Matrix dimensions must match");
        }
        Matrix result = new Matrix(rows(), columns());
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < columns(); j++) {
                result.data[i][j] = operation.applyAsDouble(data[i][j], other.data[i][j]);
            }
        }
        return result;
    }

    public Matrix multiply(double factor) {
        Matrix result = new Matrix(rows(), columns());
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < columns(); j++) {
                result.data[i][j] = data[i][j] * factor;
            }
        }
        return result;
    }

    public Matrix multiply(Matrix other) {
        if (columns() != other.rows()) {
            throw new IllegalArgumentException("Inner dimensions must match");
        }
        Matrix result = new Matrix(rows(), other.columns());
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < other.columns(); j++) {
                for (int k = 0; k < columns(); k++) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    public Matrix transpose() {
        Matrix result = new Matrix(columns(), rows());
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < columns(); j++) {
                result.data[j][i] = data[i][j];
            }
        }
        return result;
    }

    private void requireSquare() {
        if (rows() != columns()) {
            throw new IllegalStateException("Matrix must be square");
        }
    }

    private double cofactor(int row, int column) {
        if (rows() == 1) {
            return 1;
        }
        Matrix minor = new Matrix(rows() - 1, columns() - 1);
        for (int i = 0; i < minor.rows(); i++) {
            double[] source = data[i < row ? i : i + 1];
            System.arraycopy(source, 0, minor.data[i], 0, column);
            System.arraycopy(source, column + 1, minor.data[i], column, minor.columns() - column);
        }
        return (row + column) % 2 == 0 ? minor.determinant() : -minor.determinant();
    }

    public double determinant() {
        requireSquare();
        if (rows() == 1) {
            return data[0][0];
        }
        if (rows() == 2) {
            return data[0][0] * data[1][1] - data[0][1] * data[1][0];
        }
        double result = 0;
        for (int j = 0; j < columns(); j++) {
            result += data[0][j] * cofactor(0, j);
        }
        return result;
    }

    public Matrix complements() {
        requireSquare();
        Matrix result = new Matrix(rows(), columns());
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < columns(); j++) {
                result.data[i][j] = cofactor(i, j);
            }
        }
        return result;
    }

    public Matrix inverse() {
        double det = determinant();
        if (Math.abs(det) < EPS) {
            throw new ArithmeticException("Determinant is below the inversion threshold");
        }
        return complements().transpose().multiply(1.0 / det);
    }
}
