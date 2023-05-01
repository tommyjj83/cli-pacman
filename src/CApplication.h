/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CAPPLICATION_H
#define SEMESTRAL_CAPPLICATION_H


class CApplication {
    CApplication() = default;
    CApplication(const CApplication & other) = default;
    CApplication & operator= (const CApplication & other) = delete;
    ~CApplication() = default;

    void run();
};


#endif //SEMESTRAL_CAPPLICATION_H
